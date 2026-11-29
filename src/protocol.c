#include "./inc/protocol.h"
#include "./inc/config.h"
#include "./inc/gpio.h"
#include "./inc/uart1.h"
#include <string.h>

static int32_t g_temp_limit_c = DEFAULT_TEMP_LIMIT_C;
static uint32_t g_last_temp_tenths = 0U;
static uint8_t g_alarm_state = 0U;

static char g_line_buf[CMD_LINE_BUF_SIZE];
static uint16_t g_line_len = 0U;
static bool g_line_overflow = false;

static void write_uint(uint32_t val)
{
    char digits[10];
    uint32_t count = 0U;

    if (val == 0U)
    {
        uart1_write_char('0');
        return;
    }

    while (val > 0U)
    {
        digits[count++] = (char)('0' + (val % 10U));
        val /= 10U;
    }

    while (count > 0U)
    {
        uart1_write_char(digits[--count]);
    }
}

static void write_int(int32_t val)
{
    uint32_t mag;

    if (val < 0)
    {
        uart1_write_char('-');
        mag = (uint32_t)(-(val + 1)) + 1U;
    }
    else
    {
        mag = (uint32_t)val;
    }

    write_uint(mag);
}

static void send_temp_line(uint32_t tenths)
{
    uart1_write_str("TEMP:");
    write_uint(tenths / 10U);
    uart1_write_char('.');
    write_uint(tenths % 10U);
    uart1_write_char('\n');
}

static void send_alarm_line(uint8_t alarm)
{
    uart1_write_str((alarm != 0U) ? "ALARM:1\n" : "ALARM:0\n");
}

static void evaluate_alarm(bool notify_on_change)
{
    uint8_t new_alarm = ((int32_t)g_last_temp_tenths > (g_temp_limit_c * 10)) ? 1U : 0U;

    if (new_alarm != g_alarm_state)
    {
        g_alarm_state = new_alarm;
        if (notify_on_change)
        {
            send_alarm_line(g_alarm_state);
        }
    }
}

static bool parse_int32(const char *s, int32_t *out)
{
    bool neg = false;
    int32_t acc = 0;

    if ((s == NULL) || (*s == '\0'))
    {
        return false;
    }

    if (*s == '-')
    {
        neg = true;
        s++;
    }
    else if (*s == '+')
    {
        s++;
    }

    if (*s == '\0')
    {
        return false;
    }

    while (*s != '\0')
    {
        if ((*s < '0') || (*s > '9'))
        {
            return false;
        }
        int32_t digit = (int32_t)(*s - '0');
        if (acc > 200000000)
        {
            return false;
        }
        acc = (acc * 10) + digit;
        s++;
    }

    *out = neg ? -acc : acc;
    return true;
}

static void send_status(void)
{
    uart1_write_str((gpio_get_lamp() != 0U) ? "LAMP:1\n" : "LAMP:0\n");
    uart1_write_str((gpio_get_plug() != 0U) ? "PLUG:1\n" : "PLUG:0\n");
    protocol_send_door(gpio_door_is_open());
    send_temp_line(g_last_temp_tenths);
    send_alarm_line(g_alarm_state);
}

static void handle_command(const char *cmd)
{
    if (strcmp(cmd, "LAMP:1") == 0)
    {
        gpio_set_lamp(1U);
        uart1_write_str("ACK:LAMP:1\n");
    }
    else if (strcmp(cmd, "LAMP:0") == 0)
    {
        gpio_set_lamp(0U);
        uart1_write_str("ACK:LAMP:0\n");
    }
    else if (strcmp(cmd, "PLUG:1") == 0)
    {
        gpio_set_plug(1U);
        uart1_write_str("ACK:PLUG:1\n");
    }
    else if (strcmp(cmd, "PLUG:0") == 0)
    {
        gpio_set_plug(0U);
        uart1_write_str("ACK:PLUG:0\n");
    }
    else if (strncmp(cmd, "LIMIT:", 6U) == 0)
    {
        int32_t new_limit = 0;
        if (parse_int32(cmd + 6U, &new_limit))
        {
            g_temp_limit_c = new_limit;
            uart1_write_str("ACK:LIMIT:");
            write_int(g_temp_limit_c);
            uart1_write_char('\n');
            evaluate_alarm(true);
        }
    }
    else if (strcmp(cmd, "STATUS?") == 0)
    {
        send_status();
    }
}

void protocol_init(uint32_t initial_temp_tenths)
{
    g_temp_limit_c = DEFAULT_TEMP_LIMIT_C;
    g_last_temp_tenths = initial_temp_tenths;
    g_alarm_state = ((int32_t)g_last_temp_tenths > (g_temp_limit_c * 10)) ? 1U : 0U;
    g_line_len = 0U;
    g_line_overflow = false;
}

void protocol_poll_rx(void)
{
    char ch;

    while (uart1_read_char(&ch))
    {
        if (ch == '\r')
        {
            continue;
        }

        if (ch == '\n')
        {
            if ((!g_line_overflow) && (g_line_len > 0U))
            {
                g_line_buf[g_line_len] = '\0';
                handle_command(g_line_buf);
            }
            g_line_len = 0U;
            g_line_overflow = false;
            continue;
        }

        if (!g_line_overflow)
        {
            if (g_line_len < (CMD_LINE_BUF_SIZE - 1U))
            {
                g_line_buf[g_line_len++] = ch;
            }
            else
            {
                g_line_overflow = true;
            }
        }
    }
}

void protocol_on_temp_sample(uint32_t temp_tenths)
{
    g_last_temp_tenths = temp_tenths;
    send_temp_line(g_last_temp_tenths);
    evaluate_alarm(true);
}

void protocol_send_door(bool is_open)
{
    uart1_write_str(is_open ? "DOOR:OPEN\n" : "DOOR:CLOSED\n");
}
