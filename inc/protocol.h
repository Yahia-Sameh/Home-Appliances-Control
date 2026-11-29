#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>
#include <stdbool.h>

void protocol_init(uint32_t initial_temp_tenths);
void protocol_poll_rx(void);
void protocol_on_temp_sample(uint32_t temp_tenths);
void protocol_send_door(bool is_open);

#endif /* PROTOCOL_H */
