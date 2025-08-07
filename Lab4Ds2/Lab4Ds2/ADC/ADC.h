/*
 * ADC.h
 *
 * Created: 6/08/2025 11:35:02
 *  Author: pyocm
 */ 


#ifndef ADC_H_
#define ADC_H_

#include <avr/io.h>

//ADC
void ADC_init(void);
uint16_t ADCRead(uint8_t);

#endif /* ADC_H_ */