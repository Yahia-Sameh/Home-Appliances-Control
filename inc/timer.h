#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>
#include <stdbool.h>

void timer_init(void);
uint32_t timer_millis(void);
bool timer_consume_1s_flag(void);

void SysTick_Handler(void);

#endif /* TIMER_H */
