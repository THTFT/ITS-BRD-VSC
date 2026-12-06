#include "gpio.h"
#include "stm32f4xx_hal.h"
#include <stdint.h>

#define MASK_PIN_0 (0x1U)
#define MASK_PIN_1 (0x1U << 1)
#define MASK_PIN_5 (0x1U << 5)
#define MASK_PIN_6 (0x1U << 6)
#define MASK_PIN_7 (0x1U << 7)
#define MASK_CLEAR ((MASK_PIN_5 | MASK_PIN_6 | MASK_PIN_7) << 16)

static uint32_t channel_a;
static uint32_t channel_b;
static uint32_t s6; // NOLINT

static void clear_leds() {
   GPIOE->BSRR = MASK_CLEAR;
}

uint32_t read_idr() {
   uint32_t idr = GPIOF->IDR;
   return idr;
}

void update_inputs(uint32_t idr) {
   channel_a = idr & MASK_PIN_0;
   channel_b = ((idr & MASK_PIN_1) >> 1);
   s6 = ((idr & MASK_PIN_6) >> 6); // NOLINT
}

uint32_t get_channel_a() { return channel_a; }

uint32_t get_channel_b() { return channel_b; }

uint32_t get_s6() { return s6; }

void update_error_led() {
   GPIOE->BSRR = MASK_PIN_5;
}

void init_gpio() {
   clear_leds();
}