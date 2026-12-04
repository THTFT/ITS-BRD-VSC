#include "gpio.h"
#include "Legacy/stm32_hal_legacy.h"
#include "fsm.h"
#include "stm32f429xx.h"
#include <stdint.h>
#include <stdlib.h>

#define MASK_PIN_0 0x1U
#define MASK_PIN_1 (0x1U << 1)
#define MASK_PIN_5 (0x1U << 5)
#define MASK_PIN_6 (0x1U << 6)
#define MASK_PIN_7 (0x1U << 7)
#define MASK_BSRR_CLEAR (0xFFU << 16)
#define BSRR_CLEAR_OFFSET 16
#define MASK_BSRR_CLEAR_LEDS ((MASK_PIN_5 | MASK_PIN_6 | MASK_PIN_7) << BSRR_CLEAR_OFFSET)

static int buffer_counter = 0;
static int buffer_direction = 0;

uint32_t read_channels() {
   uint32_t idr = GPIOF->IDR;
   return idr;
}

void set_channels(uint32_t idr, int *channel_a, int *channel_b) {
   *channel_a = idr & MASK_PIN_0;          // NOLINT
   *channel_b = ((idr & MASK_PIN_1) >> 1); // NOLINT
}

static void set_leds_event(int counter) {
   counter = abs(counter);
   GPIOD->BSRR = MASK_BSRR_CLEAR;
   GPIOD->BSRR = (uint32_t)counter;
}

static void set_led_forwards() {
   GPIOE->BSRR = MASK_PIN_6 << BSRR_CLEAR_OFFSET;
   GPIOE->BSRR = MASK_PIN_7;
}

static void set_led_backwards() {
   GPIOE->BSRR = MASK_PIN_7 << BSRR_CLEAR_OFFSET;
   GPIOE->BSRR = MASK_PIN_6;
}

static void set_leds_direction(int direction) {
   if (direction == FORWARDS) {
      set_led_forwards();
   } else if (direction == BACKWARDS) {
      set_led_backwards();
   }
}

void set_led_error() {
   GPIOE->BSRR = MASK_PIN_6 << BSRR_CLEAR_OFFSET;
   GPIOE->BSRR = MASK_PIN_7 << BSRR_CLEAR_OFFSET;
   GPIOE->BSRR = MASK_PIN_5;
}

void set_leds() {
   int counter = get_state_counter();
   if (counter != buffer_counter) {
      set_leds_event(counter);
      buffer_counter = counter;
   }
   int direction = get_event();
   if (direction != buffer_direction) {
      set_leds_direction(direction);
      buffer_direction = direction;
   }
}

uint32_t check_s6(uint32_t idr) {
   return ((~idr & MASK_PIN_6) >> 6); // NOLINT
}

void clear_leds() {
   GPIOD->BSRR = MASK_BSRR_CLEAR;
   GPIOE->BSRR = MASK_BSRR_CLEAR_LEDS;
}
