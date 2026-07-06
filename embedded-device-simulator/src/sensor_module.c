#include "sensor_module.h"
#include "event_manager.h"
#include <stdlib.h>
#include <math.h>

static SensorReading s_last;
static int s_seq = 0;

void sensor_module_init(void) {
    s_seq = 0;
    s_last.temperature_c = 25.0f;
    s_last.voltage_v = 3.3f;
    s_last.sequence = 0;
}

void sensor_module_update(void) {
    /* Simulate mild sensor drift/noise - replace with real HW reads later */
    float noise = ((float)(rand() % 100) / 100.0f) - 0.5f;
    s_last.temperature_c += noise * 0.3f;
    s_last.voltage_v = 3.3f + (((float)(rand() % 100) / 1000.0f) - 0.05f);
    s_last.sequence = ++s_seq;

    event_manager_publish(EVENT_SENSOR_DATA, &s_last, sizeof(s_last));
}

SensorReading sensor_module_last_reading(void) {
    return s_last;
}
