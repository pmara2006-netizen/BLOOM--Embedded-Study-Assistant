/*
 * buzzer.h
 *
 * Created: 12/18/2026 6:36:27 PM
 *  Author: Mara
 */ 


#ifndef BUZZER_H
#define BUZZER_H

#include <stdint.h>

void buzzerInit(void);
void buzzerTone(uint16_t frequency, uint16_t duration);
void buzzerStop(void);
void playMelody(void);

#endif
