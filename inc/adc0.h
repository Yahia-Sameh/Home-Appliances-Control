#ifndef ADC0_H
#define ADC0_H

#include <stdint.h>

void adc0_init(void);
uint16_t adc0_read_raw(void);
uint32_t adc0_read_temp_tenths(void);

#endif /* ADC0_H */
