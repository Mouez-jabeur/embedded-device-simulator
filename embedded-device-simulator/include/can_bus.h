#ifndef CAN_BUS_H
#define CAN_BUS_H

#include <stdint.h>

#define CAN_MAX_DLC 8

typedef struct {
    uint32_t id;
    uint8_t  dlc; /* data length, 0-8 */
    uint8_t  data[CAN_MAX_DLC];
} CanFrame;

void can_bus_init(void);

/* Builds a frame and publishes EVENT_CAN_MSG */
void can_bus_send(uint32_t id, const uint8_t *data, uint8_t dlc);

void can_bus_print_last(void);

#endif /* CAN_BUS_H */
