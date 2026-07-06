#ifndef EVENT_MANAGER_H
#define EVENT_MANAGER_H

#include <stddef.h>
#include <stdint.h>

/* ---- Event types flowing through the system ----
 * Sensor Module, Scheduler and Network Stack are producers.
 * Logger, OTA Manager and CAN Bus are consumers.
 */
typedef enum {
    EVENT_SENSOR_DATA = 0,
    EVENT_SCHEDULER_TICK,
    EVENT_NETWORK_RX,
    EVENT_NETWORK_TX,
    EVENT_OTA_UPDATE,
    EVENT_CAN_MSG,
    EVENT_LOG_REQUEST,
    EVENT_TYPE_COUNT   /* keep last */
} EventType;

#define EVENT_MAX_PAYLOAD 128
#define EVENT_QUEUE_CAPACITY 64
#define EVENT_MAX_SUBSCRIBERS 8

typedef struct {
    EventType type;
    uint64_t  timestamp_ms;
    uint8_t   payload[EVENT_MAX_PAYLOAD];
    size_t    payload_size;
} Event;

typedef void (*EventHandler)(const Event *evt);

/* Lifecycle */
void event_manager_init(void);
void event_manager_shutdown(void);

/* Pub/Sub */
int  event_manager_subscribe(EventType type, EventHandler handler);
int  event_manager_publish(EventType type, const void *payload, size_t payload_size);

/* Drains the queue, dispatching every event to its subscribers.
 * Called once per simulation tick from main/scheduler. */
void event_manager_process(void);

/* Diagnostics */
size_t event_manager_pending_count(void);

#endif /* EVENT_MANAGER_H */
