/**
 * @file timer_dregeber.h
 * @author Cord Harms, Timo Hinrichs
 * @date Oktober 2026
 * @brief Header file of timer_drehgeber module.
 */

#ifndef TIMER_DREHGEBER_H
#define TIMER_DREHGEBER_H

#include <stdint.h>

/*
 ****************************************************************************************
 * @brief:  Erhöht den Timer, um den übergebenen Wert.
 *
 * @param   timer Der Wert, um den der Timer erhöht werden soll.
 *
 * @return: void
 ****************************************************************************************/
void update_timer_drehgeber(uint32_t timer_board);

/*
 ****************************************************************************************
 * @brief:  Gibt den Zeitstempel des Timers in Ticks zurück.
 *
 * @return: Ein Zeitstempel.
 ****************************************************************************************/
uint64_t get_timestamp();

/*
 ****************************************************************************************
 * @brief:  Initialisiert alle Parameter dieses Moduls auf Anfang.
 *
 * @return: void
 ****************************************************************************************/
void init_timer_drehgeber();

#endif