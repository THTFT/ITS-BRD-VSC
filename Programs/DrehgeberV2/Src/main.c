/**
 ******************************************************************************
 * @file    main.c
 * @author  Franz Korf
 * @brief   Kleines Testprogramm fuer neu erstelle Fonts.
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/

// Imports ITSBoard
#include "LCD_GUI.h"
#include "LCD_Touch.h"
#include "init.h"
#include "lcd.h"
#include "stm32f4xx_hal.h"
#include <stdint.h>

// Imports Drehgeber
#include "fsm.h"
#include "gpio.h"
#include "timer.h"
#include "timer_drehgeber.h"

static void init_drehgeber() {
   // Initiale Messung am Anfang
   uint32_t idr = read_idr();

   init_fsm();
   init_gpio();
   init_timer_drehgeber();

   update_inputs(idr);
   update_phase();
}

static void toggle_d16() {
   if(((GPIOE->IDR) & 0x1) != 1) {
         GPIOE->BSRR = 1;
      }
   else {
      GPIOE->BSRR = (1 << 16); // NOLINT
   }
}

int main(void) {
   // Initialisierung des ITS Boards
   initITSboard();
   GUI_init(DEFAULT_BRIGHTNESS);
   TP_Init(false);

   // Initialisierung des Drehgebers
   init_drehgeber();

   // SUPERLOOP
   while (1) {
      
      // toggle_d16();
      
      // Eingabe - einlesen der Sensoren
      uint32_t idr = read_idr();
      uint32_t timer = getTimeStamp();

      // Update der Zustände
      if (!get_s6()) {
         init_drehgeber();
         continue; // Zeitmanagement evtl. fatal ab hier.
      }

      update_timer_drehgeber(timer);
      update_inputs(idr);

      update_phase();
      int event = update_event();
      update_phase_counter(event);

      // Fehlerüberprüfung
      if (event == EVENT_ERROR) {
         update_error_led();
         continue;
      }

      // Berechnung der neuen Werte fuer die Aktoren


   }
}

// EOF
