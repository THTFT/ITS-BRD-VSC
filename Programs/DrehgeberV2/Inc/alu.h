/**
 * @file alu.h
 * @author Cord Harms, Timo Hinrichs
 * @date December 2026
 * @brief Header file of alu module.
 */

#ifndef ALU_H
#define ALU_H

#include <stdint.h>

/*
 ****************************************************************************************
 * @brief:  Berechnet einen Winkel, basierend auf der Anzahl der Phasenwechsel.
 *
 * @param   phase_counter_value Die Anzahl der Phasenwechsel.
 *
 * @return: Der Winkel in Grad.
 ****************************************************************************************/
double update_angle(int phase_counter_value);

/*
 ****************************************************************************************
 * @brief:  Berechnet die Winkelgeschwindigkeit.
 *
 * @param   phase_counter_value Die Anzahl der Phasenwechsel.
 *          phase_counter_timestamp Der Zeitstempel des letzten Phasenwechsels.
 *
 * @return: Die Winkelgeschwindigkeit in Grad/s.
 ****************************************************************************************/
double update_angle_velocity(int phase_counter_value,
                             uint64_t phase_counter_timestamp);

/*
 ****************************************************************************************
 * @brief:  Initialisiert alle Parameter dieses Moduls auf Anfang.
 *
 * @return: void
 ****************************************************************************************/
void init_alu();

#endif