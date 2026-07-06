#ifndef NETWORK_STACK_H
#define NETWORK_STACK_H

typedef enum {
    LINK_DOWN = 0,
    LINK_UP
} LinkState;

void network_stack_init(void);

/* Called periodically by the scheduler; simulates polling for
 * incoming packets and publishes EVENT_NETWORK_RX when data "arrives". */
void network_stack_poll(void);

/* Simulate sending a packet out; publishes EVENT_NETWORK_TX. */
void network_stack_send(const char *data, int length);

LinkState network_stack_link_state(void);
void network_stack_set_link_state(LinkState state);

#endif /* NETWORK_STACK_H */
