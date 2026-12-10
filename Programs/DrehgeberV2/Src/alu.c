#include "alu.h"
#include "timer_drehgeber.h"
#include <stdint.h>

#define DEGREES_PER_EVENT (0.3)
#define TICKS_PER_MICRO_SEC (90ULL)
#define TICKS_PER_MILLI_SEC (TICKS_PER_MICRO_SEC * 1000)
#define TICKS_PER_SEC (TICKS_PER_MILLI_SEC * 1000)
#define TICKS_PER_THREE_SEC (3 * TICKS_PER_SEC)

static int phase_counter_buffer_value;
static uint64_t phase_counter_buffer_timestamp;

double update_angle(int phase_counter_value) {
   return (phase_counter_value * DEGREES_PER_EVENT);
}

double update_angle_velocity(int phase_counter_value, // NOLINT (bugprone-easily-swappable-parameters)
                             uint64_t phase_counter_timestamp) {
   int delta_phase_counter_value =
       phase_counter_value - phase_counter_buffer_value;
   uint64_t delta_phase_counter_timestamp =
       phase_counter_timestamp - phase_counter_buffer_timestamp;

   double distance = delta_phase_counter_value * DEGREES_PER_EVENT;
   double time = ((double)delta_phase_counter_timestamp / TICKS_PER_SEC);

   if (time == 0) {
      return 0;
   }

   if ((get_timestamp() - phase_counter_timestamp) >
      TICKS_PER_THREE_SEC) {
      return 0;
   }

   // Damit die Berechnung nach 300ms Idle immer noch passt.
   if (delta_phase_counter_value != 0) {
      phase_counter_buffer_value = phase_counter_value;
      phase_counter_buffer_timestamp = phase_counter_timestamp;
   }
   /* Sollte automatisch durchs runden passieren
   if (delta_phase_counter_timestamp > ((uint64_t) TICKS_PER_THREE_SEC)) {
       return 0;
   }
   */

   return distance / time;
}

void init_alu() {
   phase_counter_buffer_value = 0;
   phase_counter_buffer_timestamp = 0;
}