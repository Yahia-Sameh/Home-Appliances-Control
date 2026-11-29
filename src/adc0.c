#include "./inc/adc0.h"
#include "./inc/./tiva-c-master/inc/tm4c123gh6pm.h"
#include "./inc/config.h"

void adc0_init(void) {
  /* Enable clocks for GPIO Port E and ADC0 */
  SYSCTL_RCGCGPIO_R |= (1U << 4);
  while ((SYSCTL_PRGPIO_R & (1U << 4)) == 0U) {
  }

  SYSCTL_RCGCADC_R |= (1U << 0);
  while ((SYSCTL_PRADC_R & (1U << 0)) == 0U) {
  }

  /* Configure PE3 (AIN0) as analog input */
  GPIO_PORTE_DIR_R &= ~ADC_PIN_MASK;
  GPIO_PORTE_AFSEL_R |= ADC_PIN_MASK;
  GPIO_PORTE_DEN_R &= ~ADC_PIN_MASK;
  GPIO_PORTE_AMSEL_R |= ADC_PIN_MASK;

  /* Configure ADC0 Sample Sequencer 3 (SS3) */
  ADC0_ACTSS_R &= ~(1U << 3);            /* Disable SS3 during configuration */
  ADC0_EMUX_R &= ~(0xFU << 12);          /* Software trigger for SS3 */
  ADC0_SSMUX3_R = 0U;                    /* Channel AIN0 (PE3) */
  ADC0_SSCTL3_R = (1U << 2) | (1U << 1); /* IE0 | END0 */
  ADC0_ISC_R = (1U << 3);                /* Clear any pending SS3 flag */
  ADC0_ACTSS_R |= (1U << 3);             /* Enable SS3 */
}

uint16_t adc0_read_raw(void) {
  uint16_t result;

  ADC0_PSSI_R = (1U << 3); /* Initiate SS3 conversion */
  while ((ADC0_RIS_R & (1U << 3)) == 0U) {
  }

  result = (uint16_t)(ADC0_SSFIFO3_R & 0x0FFFU);
  ADC0_ISC_R = (1U << 3); /* Acknowledge conversion complete */

  return result;
}

uint32_t adc0_read_temp_tenths(void) {
  uint32_t adc_raw = (uint32_t)adc0_read_raw();
  return (adc_raw * 3300U + 2047U) / 4095U;
}
