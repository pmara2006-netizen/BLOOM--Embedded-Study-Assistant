/*
 * adc.h
 *
 * Created: 12/18/2026 6:34:34 PM
 *  Author: Mara
 */ 

#ifndef ADC_H
#define ADC_H

#include <stdint.h>

void ADC_Init(void);
uint16_t ADC_Read(void);
uint16_t getSelectedTime(void);

#endif
