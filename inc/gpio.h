#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>
#include <stdbool.h>

void gpio_init(void);

void gpio_set_lamp(uint8_t on);
uint8_t gpio_get_lamp(void);

void gpio_set_plug(uint8_t on);
uint8_t gpio_get_plug(void);

/* Returns true if door is OPEN (PA4 HIGH), false if CLOSED (PA4 LOW). */
bool gpio_door_is_open(void);

/* Debounces PA4 using the 1 ms SysTick counter. Returns true on state change. */
bool gpio_door_update(uint32_t now_ms);

#endif /* GPIO_H */
