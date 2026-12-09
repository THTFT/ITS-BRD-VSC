/**
 * @file display_drehgeber.h
 * @author Cord Harms, Timo Hinrichs
 * @date Oktober 2026
 * @brief Header file of display_drehgeber module.
 */

#ifndef DISPLAY_DREHGEBER_H
#define DISPLAY_DREHGEBER_H

#include <stdbool.h>
#include <stdint.h>

void update_display_drehgeber(double angle, double angle_velocity,
                              uint64_t timer, uint64_t phase_counter_timer);

/*
 ****************************************************************************************
 * @brief:  Aktualisiert die Displayausgabe für den Winkel.
 *
 * @param   angle Der Winkel, der auf dem Display ausgegeben wird.
 *
 * @return: void
 ****************************************************************************************/
void update_display_angle(double angle);

/*
 ****************************************************************************************
 * @brief:  Initialisiert alle Parameter dieses Moduls auf Anfang.
 *
 * @return: void
 ****************************************************************************************/
void init_display_drehgeber();

#endif