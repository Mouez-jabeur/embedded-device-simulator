#ifndef LOGGER_H
#define LOGGER_H

typedef enum {
    LOG_DEBUG = 0,
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR
} LogLevel;

/* Initializes the logger and subscribes it to relevant events
 * (sensor data, network traffic, OTA/CAN activity, etc). */
void logger_init(const char *log_file_path);
void logger_shutdown(void);

void logger_log(LogLevel level, const char *fmt, ...);
void logger_set_min_level(LogLevel level);

#endif /* LOGGER_H */
