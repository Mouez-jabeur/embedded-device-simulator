#include "network_stack.h"
#include "event_manager.h"
#include <stdlib.h>
#include <string.h>

static LinkState s_link_state = LINK_DOWN;

void network_stack_init(void) {
    s_link_state = LINK_UP; /* assume connected in simulation by default */
}

void network_stack_poll(void) {
    if (s_link_state != LINK_UP) return;

    /* Simulate an inbound packet arriving ~1 in 4 polls */
    if ((rand() % 4) == 0) {
        const char *sim_payload = "PING";
        event_manager_publish(EVENT_NETWORK_RX, sim_payload, strlen(sim_payload) + 1);
    }
}

void network_stack_send(const char *data, int length) {
    if (s_link_state != LINK_UP || data == NULL) return;
    event_manager_publish(EVENT_NETWORK_TX, data, (size_t)length);
}

LinkState network_stack_link_state(void) {
    return s_link_state;
}

void network_stack_set_link_state(LinkState state) {
    s_link_state = state;
}
