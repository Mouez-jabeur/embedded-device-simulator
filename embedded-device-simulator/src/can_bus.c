#include "can_bus.h"
#include "event_manager.h"
#include <string.h>
#include <stdio.h>

static CanFrame s_last_frame;

void can_bus_init(void) {
    memset(&s_last_frame, 0, sizeof(s_last_frame));
}

void can_bus_send(uint32_t id, const uint8_t *data, uint8_t dlc) {
    if (dlc > CAN_MAX_DLC) dlc = CAN_MAX_DLC;

    s_last_frame.id = id;
    s_last_frame.dlc = dlc;
    memset(s_last_frame.data, 0, CAN_MAX_DLC);
    if (data != NULL && dlc > 0) {
        memcpy(s_last_frame.data, data, dlc);
    }

    event_manager_publish(EVENT_CAN_MSG, &s_last_frame, sizeof(s_last_frame));
}

void can_bus_print_last(void) {
    printf("  CAN id=0x%03X dlc=%u data=[", s_last_frame.id, s_last_frame.dlc);
    for (int i = 0; i < s_last_frame.dlc; i++) {
        printf("%02X%s", s_last_frame.data[i], (i < s_last_frame.dlc - 1) ? " " : "");
    }
    printf("]\n");
}
