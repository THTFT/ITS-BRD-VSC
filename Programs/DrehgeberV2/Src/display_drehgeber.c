#include "display_drehgeber.h"
#include "lcd.h"
#include "math.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define CHANGING_SYMBOLS 7
#define MAX_ANGLE_VALUE 10000
#define TEXT_ANGLE "Winkel                :  0000.0     Grad"
#define TEXT_ANGLE_VELOCITY "Winkelgeschwindigkeit :  0000.0     Grad/s"
#define TICKS_PER_MICRO_SEC (90ULL)
#define TICKS_PER_MILLI_SEC (TICKS_PER_MICRO_SEC * 1000)
#define TICKS_PER_300_MILLI_SEC (TICKS_PER_MILLI_SEC * 300)
#define X_OFFSET 24
#define Y_OFFSET_ANGLE 5
#define Y_OFFSET_ANGLE_VELOCITY 10

static bool skip_flag;
static bool skip_flag_flag;
static double angle_velocity_avg;
static int angle_velocity_avg_counter;
static uint32_t modulo_buffer;
static uint32_t counter;
static uint64_t timer_buffer;
static char string_angle[CHANGING_SYMBOLS + 1] = " 0000.0";
static char string_angle_buffer[CHANGING_SYMBOLS + 1];
static char string_angle_velocity[CHANGING_SYMBOLS + 1] = " 0000.0";
static char string_angle_velocity_buffer[CHANGING_SYMBOLS + 1];

static void init_string(char *string) {
   for (int i = 0; i < CHANGING_SYMBOLS; ++i) {
      string[i] = 0;
   }
}

static void array_copy(char *string_old, char *string_new) { // NOLINT (readability-non-const-parameter)
   for (int i = 0; i < CHANGING_SYMBOLS; ++i) {
      string_old[i] = string_new[i];
   }
}

static void update_display_values(double angle, // NOLINT (bugprone-easily-swappable-parameters)
                                  double angle_velocity) { 
   array_copy(string_angle_buffer, string_angle);
   array_copy(string_angle_velocity_buffer, string_angle_velocity);
   snprintf(string_angle, sizeof(string_angle), "% 07.1f",
            fmod(angle, MAX_ANGLE_VALUE));
   snprintf(string_angle_velocity, sizeof(string_angle_velocity), "% 07.1f",
            angle_velocity);
}

static bool update_display(char *string, char *string_buffer, int y_offset) {
   uint32_t index = counter % (CHANGING_SYMBOLS + 1);
   if (string[index] != string_buffer[index]) {
      string_buffer[index] = string[index];
      lcdGotoXY((X_OFFSET + index), y_offset);
      lcdPrintC(string[index]);
      return true;
   }
   return false;
}

void update_display_drehgeber(double angle, double angle_velocity, // NOLINT (bugprone-easily-swappable-parameters)
                              uint64_t timer, uint64_t phase_counter_timer) {
   if ((timer % TICKS_PER_300_MILLI_SEC) < modulo_buffer) {
      // Neues Interval (alle 300ms)
      update_display_values(angle,
                            (angle_velocity_avg / angle_velocity_avg_counter));
      angle_velocity_avg = 0;
      angle_velocity_avg_counter = 0;
      skip_flag = true;
      skip_flag_flag = true;
   }

   if ((!update_display(string_angle, string_angle_buffer, Y_OFFSET_ANGLE))) {
      update_display(string_angle_velocity, string_angle_velocity_buffer,
                     Y_OFFSET_ANGLE_VELOCITY);
   }

   if ((strcmp(string_angle, string_angle_buffer) == 0) &&
       (strcmp(string_angle_velocity, string_angle_velocity_buffer) == 0)) {
      skip_flag_flag = false;
   }

   ++counter;
   modulo_buffer = (uint32_t)(timer % TICKS_PER_300_MILLI_SEC);

   // Nur bei neuer Winkelgeschwindigkeit ausführen
   if ((phase_counter_timer != timer_buffer) && (!skip_flag)) {
      angle_velocity_avg += angle_velocity;
      ++angle_velocity_avg_counter;
      timer_buffer = phase_counter_timer;
   } else if (!skip_flag_flag) {
      skip_flag = false;
   }
}

void init_display_drehgeber() {
   skip_flag = true;
   skip_flag_flag = true;
   counter = 0;
   modulo_buffer = 0;
   angle_velocity_avg = 0;
   angle_velocity_avg_counter = 0;
   timer_buffer = 0;
   init_string(string_angle_buffer);
   init_string(string_angle_velocity_buffer);
   lcdGotoXY(0, Y_OFFSET_ANGLE);
   lcdPrintS(TEXT_ANGLE);
   lcdGotoXY(0, Y_OFFSET_ANGLE_VELOCITY);
   lcdPrintS(TEXT_ANGLE_VELOCITY);
}