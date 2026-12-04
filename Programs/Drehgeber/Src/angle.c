#include "angle.h"
#include "fsm.h"
#include "timer_fsm.h"
#include <stdint.h>
#include <math.h>

#define DEGREES_PER_EVENT (0.3)
#define ONE_SECOND 90000000
#define DISPLAY_UPDATE_INTERVAL_TICKS 27000000
#define IDLE_TIMEOUT_TICKS 270000000
#define MEASURING_RANGE 9999

static uint32_t timer;

static int update_angle() {
   int error_code = 0;
   angle = fmod(DEGREES_PER_EVENT * get_state_counter(), MEASURING_RANGE);
   return 0;
}

static void update_angle_velocity() {
   angle_velocity = (get_state_counter_diff() * DEGREES_PER_EVENT) /
                    ((double)get_event_duration() / ONE_SECOND);
}

int update() {
   timer += get_time_diff();
   if ((timer > IDLE_TIMEOUT_TICKS) && (get_event() == IDLE)) {
      angle_velocity = 0;
      return 0;
   }
   if (get_event() != IDLE) {
      timer = 0;
   }
   update_angle_velocity();
   return update_angle();
}

double get_angle() { return angle; }

double get_angle_velocity() { return angle_velocity; }

void init_angle() { timer = 0; }