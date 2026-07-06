#ifndef SENSOR_MODULE_H
#define SENSOR_MODULE_H

typedef struct {
    float temperature_c;
    float voltage_v;
    int   sequence;
} SensorReading;

void sensor_module_init(void);

/* Produces one simulated reading and publishes EVENT_SENSOR_DATA */
void sensor_module_update(void);

SensorReading sensor_module_last_reading(void);

#endif /* SENSOR_MODULE_H */
