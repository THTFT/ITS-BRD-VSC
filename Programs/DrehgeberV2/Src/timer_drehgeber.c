#include "timer_drehgeber.h"
#include <stdint.h>

static uint64_t timer;
static uint32_t time;
static uint32_t time_buffer;

void update_timer_drehgeber(uint32_t timer_board) {
   time_buffer = time;
   time = timer_board;
   timer += (time - time_buffer);
}

uint64_t get_timestamp() { return timer; }

void init_timer_drehgeber() {
   timer = 0;
   time = 0;
   time_buffer = 0;
}

// uint32_t get_time_diff() { return time - time_buffer; }