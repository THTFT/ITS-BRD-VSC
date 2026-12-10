#include "fsm.h"
#include "gpio.h"
#include "timer_drehgeber.h"
#include <stdint.h>

#define PHASE_A 0
#define PHASE_B 1
#define PHASE_C 2
#define PHASE_D 3

static value_ddc phase;
static value_ddc phase_buffer;

static value_ddc event_now;

static value_ddc phase_counter;

static const int PHASE_LOOKUP[][2] = {{PHASE_A, PHASE_D}, {PHASE_B, PHASE_C}};
static const int EVENT_LOOKUP[][4] = {{IDLE, FORWARDS, EVENT_ERROR, BACKWARDS},
                                      {BACKWARDS, IDLE, FORWARDS, EVENT_ERROR},
                                      {EVENT_ERROR, BACKWARDS, IDLE, FORWARDS},
                                      {FORWARDS, EVENT_ERROR, BACKWARDS, IDLE},};

void update_phase() {
   phase_buffer = phase;
   phase = (value_ddc){PHASE_LOOKUP[get_channel_a()][get_channel_b()],
                       get_timestamp(),};
}

int update_event() {
   event_now = (value_ddc){EVENT_LOOKUP[phase_buffer.value][phase.value],
                           get_timestamp(),};
   return event_now.value;
}

void update_phase_counter(int event) {
   if (event != IDLE) {
      phase_counter =
          (value_ddc){(phase_counter.value += event), get_timestamp()};
   }
}

int get_phase_counter_value() { return phase_counter.value; }

uint64_t get_phase_counter_timestamp() { return phase_counter.timestamp; }

void init_fsm() {
   event_now = (value_ddc){IDLE, 0};
   phase_counter = (value_ddc){0, 0};
}

void init_phase_buffer() {
   phase_buffer = phase;
}