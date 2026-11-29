#include "./inc/config.h"
#include "./inc/gpio.h"
#include "./inc/adc0.h"
#include "./inc/uart1.h"
#include "./inc/timer.h"
#include "./inc/protocol.h"
#include "./inc/./tiva-c-master/inc/tm4c123gh6pm.h"

extern void (* const g_pfnVectors[])(void);

static void (*g_ram_vtable[VTABLE_NUM_ENTRIES])(void)
    __attribute__((section("vtable"), aligned(1024)));

static void install_ram_vtable(void)
{
    uint32_t i;

    for (i = 0U; i < VTABLE_NUM_ENTRIES; i++)
    {
        g_ram_vtable[i] = g_pfnVectors[i];
    }

    g_ram_vtable[VEC_SYSTICK] = SysTick_Handler;
    g_ram_vtable[VEC_UART1] = UART1_Handler;

    NVIC_VTABLE_R = (uint32_t)g_ram_vtable;
    __asm volatile ("dsb\n\tisb" ::: "memory");
}

int main(void)
{
    __asm volatile ("cpsid i" ::: "memory");

    install_ram_vtable();

    gpio_init();
    adc0_init();
    uart1_init();
    timer_init();

    protocol_init(adc0_read_temp_tenths());

    __asm volatile ("cpsie i" ::: "memory");

    while (1)
    {
        protocol_poll_rx();

        if (gpio_door_update(timer_millis()))
        {
            protocol_send_door(gpio_door_is_open());
        }

        if (timer_consume_1s_flag())
        {
            protocol_on_temp_sample(adc0_read_temp_tenths());
        }
    }

    return 0;
}
