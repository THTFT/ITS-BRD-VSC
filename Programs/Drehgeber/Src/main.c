/**
 ******************************************************************************
 * @file    main.c
 * @author  Franz Korf
 * @brief   Kleines Testprogramm fuer neu erstelle Fonts.
 ******************************************************************************
 */
/* Includes ------------------------------------------------------------------*/

#include "LCD_GUI.h"
#include "LCD_Touch.h"
#include "angle.h"
#include "display_fsm.h"
#include "fsm.h"
#include "gpio.h"
#include "init.h"
#include "main.h"
#include "timer.h"
#include "timer_fsm.h"
#include <stdint.h>

#define BSRR_MASK_CLEAR_8 (1 << 16)
static void init() {
   init_timer_fsm();
   init_display_fsm();
   init_fsm();
   init_angle();
   initTimer();
}

int main(void) {

   // Initialisierungen
   initITSboard();               // Initialisierung des ITS Boards
   GUI_init(DEFAULT_BRIGHTNESS); // Initialisierung des LCD Boards mit Touch
   TP_Init(false);               // Initialisierung des LCD Boards mit Touch
   init();

   // SUPERLOOP
   // const int POLL_DELAY = 1000;
   while (1) {
      /*
      uint16_t idr2 = GPIOE->IDR;
      int result= idr2 & 0x1;
      if(result != 1) {
         GPIOE->BSRR = 1;
      }
      else {
         GPIOE->BSRR = BSRR_MASK_CLEAR_8;
      }
      */

      // Eingabe - einlesen der Sensoren
      uint32_t idr = read_channels();
      uint32_t timer = getTimeStamp();


      // Update der Zustände
      if (get_event() == STATE_ERROR) {
         set_led_error();
         continue;
      }

      update_timer(timer);
      int is_new = update_state(idr);
      

      // Berechnung der neuen Werte fuer die Aktoren
      calc_values();
      update();

      // Ausgabe - treiben der Aktoren
      update_display_fsm(is_new);
      set_leds();

      if (check_s6(idr)) {
         init();
         clear_leds();
      }
   }
}
// 76,5 mikro


// 1 000ms / 1,260ms = 793 * 0,3 = 238 Grad/s
//  EOF