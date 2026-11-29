#include "./inc/gpio.h"
#include "./inc/./tiva-c-master/inc/tm4c123gh6pm.h"
#include "./inc/config.h"

static uint8_t g_lamp_state = 0U;
static uint8_t g_plug_state = 0U;

static bool g_door_stable_open = false;
static bool g_door_last_raw_open = false;
static uint32_t g_door_last_change_ms = 0U;

static bool gpio_read_door_raw_open(void) {
  return (GPIO_PORTA_DATA_R & DOOR_PIN_MASK) != 0U;
}

static void gpio_drive_relay(uint32_t pin_mask, uint8_t on) {
#if RELAY_ACTIVE_LOW
  if (on != 0U) {
    GPIO_PORTA_DATA_R &= ~pin_mask;
  } else {
    GPIO_PORTA_DATA_R |= pin_mask;
  }
#else
  if (on != 0U) {
    GPIO_PORTA_DATA_R |= pin_mask;
  } else {
    GPIO_PORTA_DATA_R &= ~pin_mask;
  }
#endif
}

void gpio_init(void) {
  /* Enable clock for GPIO Port A */
  SYSCTL_RCGCGPIO_R |= (1U << 0);
  while ((SYSCTL_PRGPIO_R & (1U << 0)) == 0U) {
  }

  /* Disable analog and alternate functions on PA2, PA3, PA4 */
  GPIO_PORTA_AMSEL_R &= ~(LAMP_PIN_MASK | PLUG_PIN_MASK | DOOR_PIN_MASK);
  GPIO_PORTA_AFSEL_R &= ~(LAMP_PIN_MASK | PLUG_PIN_MASK | DOOR_PIN_MASK);
  GPIO_PORTA_PCTL_R &= ~((0xFU << 8) | (0xFU << 12) | (0xFU << 16));

  /* PA2, PA3 outputs; PA4 input */
  GPIO_PORTA_DIR_R |= (LAMP_PIN_MASK | PLUG_PIN_MASK);
  GPIO_PORTA_DIR_R &= ~DOOR_PIN_MASK;

  /* Internal pull-up on PA4 (door switch to GND: CLOSED=LOW, OPEN=HIGH) */
  GPIO_PORTA_PUR_R |= DOOR_PIN_MASK;

  /* Digital enable on PA2, PA3, PA4 */
  GPIO_PORTA_DEN_R |= (LAMP_PIN_MASK | PLUG_PIN_MASK | DOOR_PIN_MASK);

  /* Default relays OFF */
  gpio_set_lamp(0U);
  gpio_set_plug(0U);

  /* Sample initial door state */
  g_door_stable_open = gpio_read_door_raw_open();
  g_door_last_raw_open = g_door_stable_open;
  g_door_last_change_ms = 0U;
}

void gpio_set_lamp(uint8_t on) {
  g_lamp_state = (on != 0U) ? 1U : 0U;
  gpio_drive_relay(LAMP_PIN_MASK, g_lamp_state);
}

uint8_t gpio_get_lamp(void) { return g_lamp_state; }

void gpio_set_plug(uint8_t on) {
  g_plug_state = (on != 0U) ? 1U : 0U;
  gpio_drive_relay(PLUG_PIN_MASK, g_plug_state);
}

uint8_t gpio_get_plug(void) { return g_plug_state; }

bool gpio_door_is_open(void) { return g_door_stable_open; }

bool gpio_door_update(uint32_t now_ms) {
  bool raw_open = gpio_read_door_raw_open();

  if (raw_open != g_door_last_raw_open) {
    g_door_last_raw_open = raw_open;
    g_door_last_change_ms = now_ms;
  }

  if ((raw_open != g_door_stable_open) &&
      ((now_ms - g_door_last_change_ms) >= DOOR_DEBOUNCE_MS)) {
    g_door_stable_open = raw_open;
    return true;
  }

  return false;
}
