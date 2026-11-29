#include "./inc/timer.h"
#include "./inc/config.h"
#include "./inc/./tiva-c-master/inc/tm4c123gh6pm.h"

static volatile uint32_t g_ms_ticks = 0U;
static volatile uint32_t g_sec_accum = 0U;
static volatile uint8_t g_sec_flag = 0U;

void timer_init(void)
{
    NVIC_ST_CTRL_R = 0U;
    NVIC_ST_RELOAD_R = SYSTICK_RELOAD_1MS;
    NVIC_ST_CURRENT_R = 0U;

    /* Enable SysTick with system clock (bit 2), interrupt (bit 1), enable (bit 0) */
    NVIC_ST_CTRL_R = (1U << 2) | (1U << 1) | (1U << 0);
}

void SysTick_Handler(void)
{
    g_ms_ticks++;
    g_sec_accum++;
    if (g_sec_accum >= TEMP_REPORT_PERIOD_MS)
    {
        g_sec_accum = 0U;
        g_sec_flag = 1U;
    }
}

uint32_t timer_millis(void)
{
    return g_ms_ticks;
}

bool timer_consume_1s_flag(void)
{
    if (g_sec_flag != 0U)
    {
        g_sec_flag = 0U;
        return true;
    }
    return false;
}
