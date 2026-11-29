#ifndef CONFIG_H
#define CONFIG_H

#include <stdint.h>
#include <stdbool.h>

/* System clock: default 16 MHz PIOSC */
#define SYSCLK_HZ              16000000U

/* Relay board polarity: 0 = active-high, 1 = active-low */
#define RELAY_ACTIVE_LOW       0

/* GPIO Port A pins */
#define LAMP_PIN_MASK          (1U << 2)   /* PA2: Lamp relay IN */
#define PLUG_PIN_MASK          (1U << 3)   /* PA3: Plug relay IN */
#define DOOR_PIN_MASK          (1U << 4)   /* PA4: Magnetic door switch (PUR) */

/* GPIO Port B pins (UART1) */
#define UART1_RX_MASK          (1U << 0)   /* PB0: U1Rx */
#define UART1_TX_MASK          (1U << 1)   /* PB1: U1Tx */

/* GPIO Port E pins (ADC0 AIN0) */
#define ADC_PIN_MASK           (1U << 3)   /* PE3: LM35 analog input */

/* UART1 9600 baud at 16 MHz: 16,000,000 / (16 * 9600) = 104.1667 */
#define UART1_IBRD_VAL         104U
#define UART1_FBRD_VAL         11U
#define UART1_RX_BUF_SIZE      128U        /* Must be a power of 2 */

/* Timing & debouncing */
#define SYSTICK_RELOAD_1MS     ((SYSCLK_HZ / 1000U) - 1U)
#define DOOR_DEBOUNCE_MS       50U
#define TEMP_REPORT_PERIOD_MS  1000U

/* Protocol defaults */
#define DEFAULT_TEMP_LIMIT_C   30
#define CMD_LINE_BUF_SIZE      64U

/* Vector table relocation (matches TI startup_gcc.c / *.ld) */
#define VTABLE_NUM_ENTRIES     155U
#define VEC_SYSTICK            15U
#define VEC_UART1              22U

#endif /* CONFIG_H */
