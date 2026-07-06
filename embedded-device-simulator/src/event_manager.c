#include "event_manager.h"
#include <string.h>
#include <stdio.h>
#include <time.h>

static Event s_queue[EVENT_QUEUE_CAPACITY];
static size_t s_head = 0;
static size_t s_tail = 0;
static size_t s_count = 0;

static EventHandler s_subscribers[EVENT_TYPE_COUNT][EVENT_MAX_SUBSCRIBERS];
static size_t       s_subscriber_count[EVENT_TYPE_COUNT];

static uint64_t now_ms(void) {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000ULL + (uint64_t)(ts.tv_nsec / 1000000ULL);
}

void event_manager_init(void) {
    s_head = s_tail = s_count = 0;
    memset(s_subscriber_count, 0, sizeof(s_subscriber_count));
    memset(s_subscribers, 0, sizeof(s_subscribers));
}

void event_manager_shutdown(void) {
    s_head = s_tail = s_count = 0;
}

int event_manager_subscribe(EventType type, EventHandler handler) {
    if (type < 0 || type >= EVENT_TYPE_COUNT || handler == NULL) {
        return -1;
    }
    if (s_subscriber_count[type] >= EVENT_MAX_SUBSCRIBERS) {
        return -2; /* subscriber table full */
    }
    s_subscribers[type][s_subscriber_count[type]++] = handler;
    return 0;
}

int event_manager_publish(EventType type, const void *payload, size_t payload_size) {
    if (type < 0 || type >= EVENT_TYPE_COUNT) {
        return -1;
    }
    if (s_count >= EVENT_QUEUE_CAPACITY) {
        fprintf(stderr, "[event_manager] queue full, dropping event type=%d\n", type);
        return -2;
    }
    if (payload_size > EVENT_MAX_PAYLOAD) {
        payload_size = EVENT_MAX_PAYLOAD; /* truncate defensively */
    }

    Event *slot = &s_queue[s_tail];
    slot->type = type;
    slot->timestamp_ms = now_ms();
    slot->payload_size = payload_size;
    if (payload != NULL && payload_size > 0) {
        memcpy(slot->payload, payload, payload_size);
    }

    s_tail = (s_tail + 1) % EVENT_QUEUE_CAPACITY;
    s_count++;
    return 0;
}

void event_manager_process(void) {
    while (s_count > 0) {
        Event evt = s_queue[s_head];
        s_head = (s_head + 1) % EVENT_QUEUE_CAPACITY;
        s_count--;

        for (size_t i = 0; i < s_subscriber_count[evt.type]; i++) {
            s_subscribers[evt.type][i](&evt);
        }
    }
}

size_t event_manager_pending_count(void) {
    return s_count;
}
