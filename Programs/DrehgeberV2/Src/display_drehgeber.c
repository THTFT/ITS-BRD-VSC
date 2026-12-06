#include "display_drehgeber.h"
#include "lcd.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define CHANGING_SYMBOLS 7
#define TEXT_ANGLE "Winkel                :  0000.0     Grad"
#define TEXT_ANGLE_VELOCITY "Winkelgeschwindigkeit :  0000.0     Grad/s"
#define TICKS_PER_MICRO_SEC (90)
#define TICKS_PER_MILLI_SEC (TICKS_PER_MICRO_SEC * 1000)
#define TICKS_PER_300_MILLI_SEC (TICKS_PER_MILLI_SEC * 300)
#define X_OFFSET 24
#define Y_OFFSET_ANGLE 5
#define Y_OFFSET_ANGLE_VELOCITY 10

static uint32_t modulo_buffer;
static uint32_t counter;
static char string_angle[CHANGING_SYMBOLS+1] = " 0000.0";
static char string_angle_buffer[CHANGING_SYMBOLS+1];
static char string_angle_velocity[CHANGING_SYMBOLS+1] = " 0000.0";
static char string_angle_velocity_buffer[CHANGING_SYMBOLS+1];

static int count_shifts(char *string) { // NOLINT
   int counter = 0;
   for (int i = (CHANGING_SYMBOLS - 1); i >= 0; --i) {
      if (string[i] == '.') {
         break;
      }
      counter++;
   }
   return counter - 1;
}

static void array_shift_right(char *string) {
   for (int i = CHANGING_SYMBOLS - 1; i > 0; --i) {
      string[i] = string[i - 1];
   }
}

static void array_shift_left(char *string) {
   for (int i = 0; i < CHANGING_SYMBOLS; ++i) {
      string[i] = string[i + 1];
   }
}

static char align_sign(char *string) {
   char sign = ' ';
   if (string[0] == '-') {
      sign = '-';
      // string[0] = '0';
      array_shift_left(string);
   }
   return sign;
}

static void array_align(char *string) {
   char sign = ' ';
   int shift_counter = 0;

   sign = align_sign(string);

   shift_counter = count_shifts(string);

   // shift array
   int count_doku = 0;
   while (shift_counter > 0) {
      array_shift_right(string);
      string[count_doku] = '0';
      --shift_counter;
      ++count_doku;
   }

   string[0] = sign;
}

static void init_string(char *string) {
   for (int i = 0; i < CHANGING_SYMBOLS; ++i) {
      string[i] = 0;
   }
}

static void array_copy(char *string_old, char *string_new) { // NOLINT
   for (int i = 0; i < CHANGING_SYMBOLS; ++i) {
      string_old[i] = string_new[i];
   }
}

static void update_display_values(double angle, double angle_velocity) {
    array_copy(string_angle_buffer, string_angle);
    array_copy(string_angle_velocity_buffer, string_angle_velocity);
    init_string(string_angle);
    init_string(string_angle_velocity);
    snprintf(string_angle, (CHANGING_SYMBOLS + 1), "%.1f", angle);
    snprintf(string_angle_velocity, (CHANGING_SYMBOLS + 1), "%.1f", angle_velocity);
    array_align(string_angle);
    array_align(string_angle_velocity);
}

static bool update_display(char* string, char* string_buffer, int y_offset) {
    int index = counter % CHANGING_SYMBOLS;
    if (string[index] != string_buffer[index]) {
        string_buffer[index] = string[index];
        lcdGotoXY((X_OFFSET+index), y_offset);
        lcdPrintC(string[index]);
        return true;
    }
    return false;
}

void update_display_drehgeber(double angle, double angle_velocity, uint64_t timer) {
    if ((timer % TICKS_PER_300_MILLI_SEC) < modulo_buffer) {
        modulo_buffer = (uint32_t)(timer % TICKS_PER_300_MILLI_SEC);
        update_display_values(angle, angle_velocity);
    }
    if (!update_display(string_angle, string_angle_buffer, Y_OFFSET_ANGLE)) {
        update_display(string_angle_velocity, string_angle_velocity_buffer, Y_OFFSET_ANGLE_VELOCITY);
    }
    ++counter;
}

void init_display_drehgeber() {
    modulo_buffer = 0;
    counter = 0;
    lcdGotoXY(0, Y_OFFSET_ANGLE);
    lcdPrintS(TEXT_ANGLE);
    lcdGotoXY(0, Y_OFFSET_ANGLE_VELOCITY);
    lcdPrintS(TEXT_ANGLE_VELOCITY);
}