/**
 * @file gpio.h
 * @author Cord Harms, Timo Hinrichs
 * @date December 2026
 * @brief Header file of gpio module.
 */

#ifndef GPIO_H
#define GPIO_H

#include <stdint.h>

/*
 ****************************************************************************************
 * @brief:  Diese funktion liesst das input data register von dem GPIO device.
 *
 * @return: Der binnärcodierte Wert des IDR Registers.
 ****************************************************************************************/
uint32_t read_idr();

/*
 ****************************************************************************************
 * @brief:  -
 *
 * @return: -
 ****************************************************************************************/
void update_inputs(uint32_t idr);

/*
 ****************************************************************************************
 * @brief:  Gibt den zuletzt gemessenen Wert von Channel A aus.
 *
 * @return: 0: Kein Signal gemessen oder 1: Ein Hoch-Signal gemessen.
 ****************************************************************************************/
uint32_t get_channel_a();

/*
 ****************************************************************************************
 * @brief:  Gibt den zuletzt gemessenen Wert von Channel A aus.
 *
 * @return: 0: Kein Signal gemessen oder 1: Ein Hoch-Signal gemessen.
 ****************************************************************************************/
uint32_t get_channel_b();

/*
 ****************************************************************************************
 * @brief:  Gibt den aktuellen Wert des Buttons S6 zurück.
 *
 * @return: 0: Der Button wurde gedrückt oder 1: Der Button wurde nicht
 *gedrückt.
 ****************************************************************************************/
uint32_t get_s6();

/*
 ****************************************************************************************
 * @brief:  Setzt die LEDs für einen Fehlerzustand.
 *
 * @return: void
 ****************************************************************************************/
void update_error_led();

/*
 ****************************************************************************************
 * @brief:  Setzt die LEDs für die Richtung und den Phasenzähler.
 *
 * @return: void
 ****************************************************************************************/
void set_leds(int event_value, int phase_counter_value);

/*
 ****************************************************************************************
 * @brief:  Initialisiert alle Parameter dieses Moduls auf Anfang.
 *
 * @return: void
 ****************************************************************************************/
void init_gpio();

#endif