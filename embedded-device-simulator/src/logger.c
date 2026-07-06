#include "logger.h"
#include "event_manager.h"
#include "sensor_module.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <time.h>

static FILE *s_log_file = NULL;
static LogLevel s_min_level = LOG_DEBUG;

static const char *level_str(LogLevel level) {
    switch (level) {
        case LOG_DEBUG: return "DEBUG";
        case LOG_INFO:  return "INFO";
        case LOG_WARN:  return "WARN";
        case LOG_ERROR: return "ERROR";
        default:        return "?????";
    }
}

static void write_line(LogLevel level, const char *msg) {
    if (level < s_min_level) return;

    time_t t = time(NULL);
    struct tm tm_info;
    localtime_r(&t, &tm_info);
    char timebuf[32];
    strftime(timebuf, sizeof(timebuf), "%H:%M:%S", &tm_info);

    printf("[%s] [%-5s] %s\n", timebuf, level_str(level), msg);
    if (s_log_file) {
        fprintf(s_log_file, "[%s] [%-5s] %s\n", timebuf, level_str(level), msg);
        fflush(s_log_file);
    }
}

/* ---- Event subscribers: Logger listens to nearly everything ---- */

static void on_sensor_data(const Event *evt) {
    SensorReading r;
    memcpy(&r, evt->payload, sizeof(r));
    char buf[96];
    snprintf(buf, sizeof(buf), "sensor #%d temp=%.2fC volt=%.2fV",
             r.sequence, r.temperature_c, r.voltage_v);
    write_line(LOG_DEBUG, buf);
}

static void on_network_rx(const Event *evt) {
    char buf[160];
    snprintf(buf, sizeof(buf), "network RX (%zu bytes): %.*s",
             evt->payload_size, (int)evt->payload_size, (const char *)evt->payload);
    write_line(LOG_INFO, buf);
}

static void on_can_msg(const Event *evt) {
    char buf[96];
    snprintf(buf, sizeof(buf), "CAN frame observed (%zu bytes)", evt->payload_size);
    write_line(LOG_DEBUG, buf);
}

static void on_ota_update(const Event *evt) {
    char buf[96];
    snprintf(buf, sizeof(buf), "OTA event (%zu bytes payload)", evt->payload_size);
    write_line(LOG_WARN, buf);
}

void logger_init(const char *log_file_path) {
    s_min_level = LOG_DEBUG;
    if (log_file_path != NULL) {
        s_log_file = fopen(log_file_path, "a");
        if (!s_log_file) {
            fprintf(stderr, "[logger] warning: could not open log file '%s'\n", log_file_path);
        }
    }

    event_manager_subscribe(EVENT_SENSOR_DATA, on_sensor_data);
    event_manager_subscribe(EVENT_NETWORK_RX, on_network_rx);
    event_manager_subscribe(EVENT_CAN_MSG, on_can_msg);
    event_manager_subscribe(EVENT_OTA_UPDATE, on_ota_update);

    write_line(LOG_INFO, "logger initialized");
}

void logger_shutdown(void) {
    if (s_log_file) {
        fclose(s_log_file);
        s_log_file = NULL;
    }
}

void logger_log(LogLevel level, const char *fmt, ...) {
    char buf[256];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf, sizeof(buf), fmt, args);
    va_end(args);
    write_line(level, buf);
}

void logger_set_min_level(LogLevel level) {
    s_min_level = level;
}
