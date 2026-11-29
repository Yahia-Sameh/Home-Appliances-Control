#include "./inc/uart1.h"
#include "./inc/config.h"
#include "./inc/./tiva-c-master/inc/tm4c123gh6pm.h"

static volatile uint8_t g_rx_buf[UART1_RX_BUF_SIZE];
static volatile uint16_t g_rx_head = 0U;
static volatile uint16_t g_rx_tail = 0U;

void uart1_init(void)
{
    /* Enable clocks for UART1 and GPIO Port B */
    SYSCTL_RCGCUART_R |= (1U << 1);
    while ((SYSCTL_PRUART_R & (1U << 1)) == 0U)
    {
    }

    SYSCTL_RCGCGPIO_R |= (1U << 1);
    while ((SYSCTL_PRGPIO_R & (1U << 1)) == 0U)
    {
    }

    /* Configure PB0 (U1Rx) and PB1 (U1Tx) */
    GPIO_PORTB_AFSEL_R |= (UART1_RX_MASK | UART1_TX_MASK);
    GPIO_PORTB_PCTL_R = (GPIO_PORTB_PCTL_R & ~0x000000FFU) | 0x00000011U;
    GPIO_PORTB_DEN_R |= (UART1_RX_MASK | UART1_TX_MASK);
    GPIO_PORTB_AMSEL_R &= ~(UART1_RX_MASK | UART1_TX_MASK);

    /* Disable UART1 while configuring */
    UART1_CTL_R &= ~(1U << 0);

    /* 9600 baud at 16 MHz */
    UART1_IBRD_R = UART1_IBRD_VAL;
    UART1_FBRD_R = UART1_FBRD_VAL;

    /* 8-bit, no parity, 1 stop bit, FIFOs enabled */
    UART1_LCRH_R = (3U << 5) | (1U << 4);

    /* Use system clock (16 MHz PIOSC) */
    UART1_CC_R = 0U;

    /* Clear all pending interrupts and unmask RX + RX timeout */
    UART1_ICR_R = 0x7FFU;
    UART1_IM_R = (1U << 4) | (1U << 6);

    /* Enable UART1, TXE, RXE */
    UART1_CTL_R = (1U << 0) | (1U << 8) | (1U << 9);

    /* Enable UART1 IRQ (IRQ 6) in NVIC */
    NVIC_EN0_R = (1U << 6);
}

void UART1_Handler(void)
{
    uint32_t status = UART1_MIS_R;
    UART1_ICR_R = status;

    while ((UART1_FR_R & (1U << 4)) == 0U)
    {
        uint8_t byte = (uint8_t)(UART1_DR_R & 0xFFU);
        uint16_t next = (uint16_t)((g_rx_head + 1U) & (UART1_RX_BUF_SIZE - 1U));
        if (next != g_rx_tail)
        {
            g_rx_buf[g_rx_head] = byte;
            g_rx_head = next;
        }
    }
}

void uart1_write_char(char c)
{
    while ((UART1_FR_R & (1U << 5)) != 0U)
    {
    }
    UART1_DR_R = (uint32_t)(uint8_t)c;
}

void uart1_write_str(const char *s)
{
    while (*s != '\0')
    {
        uart1_write_char(*s++);
    }
}

bool uart1_read_char(char *out)
{
    if (g_rx_tail == g_rx_head)
    {
        return false;
    }

    *out = (char)g_rx_buf[g_rx_tail];
    g_rx_tail = (uint16_t)((g_rx_tail + 1U) & (UART1_RX_BUF_SIZE - 1U));
    return true;
}
