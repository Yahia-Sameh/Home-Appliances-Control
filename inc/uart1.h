#ifndef UART1_H
#define UART1_H

#include <stdint.h>
#include <stdbool.h>

void uart1_init(void);
void uart1_write_char(char c);
void uart1_write_str(const char *s);
bool uart1_read_char(char *out);

void UART1_Handler(void);

#endif /* UART1_H */
