#include "gpio.h"
#include "fsm.h"
#include "stm32f429xx.h"

#include <stdint.h>
#include <stdlib.h>

#define BSRR_CLEAR_OFFSET (16U)
#define MASK_PIN_0 (0x1U)
#define MASK_PIN_1 (0x1U << 1)
#define MASK_PIN_5 (0x1U << 5)
#define MASK_PIN_6 (0x1U << 6)
#define MASK_PIN_7 (0x1U << 7)
#define MASK_CLEAR ((MASK_PIN_5 | MASK_PIN_6 | MASK_PIN_7) << BSRR_CLEAR_OFFSET)
#define MASK_CLEAR_BSRR (0xFFU << BSRR_CLEAR_OFFSET)

static int event_value_buffer;
static int phase_counter_value_buffer;
static uint32_t channel_a;
static uint32_t channel_b;
static uint32_t s6; // NOLINT (readability-identifier-length)

static void clear_leds() {
   GPIOE->BSRR = MASK_CLEAR;
   GPIOD->BSRR = MASK_CLEAR_BSRR;

}

uint32_t read_idr() {
   uint32_t idr = GPIOF->IDR;
   return idr;
}

void update_inputs(uint32_t idr) {
   channel_a = idr & MASK_PIN_0;
   channel_b = ((idr & MASK_PIN_1) >> 1);
   s6 = ((idr & MASK_PIN_6) >> 6); // NOLINT (readability-magic-numbers)
}

uint32_t get_channel_a() { return channel_a; }

uint32_t get_channel_b() { return channel_b; }

uint32_t get_s6() { return s6; }

void update_error_led() { GPIOE->BSRR = MASK_PIN_5; }

static void set_led_forwards() {
   GPIOE->BSRR = MASK_PIN_6 << BSRR_CLEAR_OFFSET;
   GPIOE->BSRR = MASK_PIN_7;
}

static void set_led_backwards() {
   GPIOE->BSRR = MASK_PIN_7 << BSRR_CLEAR_OFFSET;
   GPIOE->BSRR = MASK_PIN_6;
}

static void set_led_event(int event) {
   if (event == FORWARDS) {
      set_led_forwards();
   } else if (event == BACKWARDS) {
      set_led_backwards();
   }
}

static void set_led_phase_counter(int phase_counter) {
   GPIOD->BSRR = MASK_CLEAR_BSRR;
   GPIOD->BSRR = (uint32_t)abs(phase_counter);
}

void set_leds(int event_value, int phase_counter_value) { // NOLINT (bugprone-easily-swappable-parameters)
   if (event_value != event_value_buffer) {
      set_led_event(event_value);
      event_value_buffer = event_value;
   }
   if (phase_counter_value != phase_counter_value_buffer) {
      set_led_phase_counter(phase_counter_value);
      phase_counter_value_buffer = phase_counter_value;
   }
}

void init_gpio() {
   event_value_buffer = 0;
   phase_counter_value_buffer = 0;
   clear_leds();
}