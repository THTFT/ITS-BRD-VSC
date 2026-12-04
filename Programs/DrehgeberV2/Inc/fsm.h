/**
 * @file fms.h
 * @author Cord Harms, Timo Hinrichs
 * @date Oktober 2026
 * @brief Header file of fsm module.
 */

#ifndef FSM_H
#define FSM_H

#include <stdint.h>

#define EVENT_ERROR (67)

typedef struct {
   int value;
   uint64_t timestamp;
} value_ddc;

/*
 ****************************************************************************************
 * @brief:  Aktualisiert die aktuell gemessene Phase.
 *
 * @return: void
 ****************************************************************************************/
void update_phase();

/*
 ****************************************************************************************
 * @brief:  Aktualisiert das aktuelle Ereignis.
 *
 * @return: Gibt das aktuelle Ereignis zurück.
 ****************************************************************************************/
int update_event();

/*
 ****************************************************************************************
 * @brief:  Aktualisiert den Phasenzähler.
 *
 * @return: void
 ****************************************************************************************/
void update_phase_counter(int event);

/*
 ****************************************************************************************
 * @brief:  Initialisiert alle Parameter dieses Moduls auf Anfang.
 *
 * @return: void
 ****************************************************************************************/
void init_fsm();

#endif