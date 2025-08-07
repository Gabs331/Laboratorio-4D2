/*
 * ADC.c
 *
 * Created: 6/08/2025 11:34:21
 *  Author: pyocm
 */ 
#include "ADC.h"

void ADC_init(void){
	// Selecciona VCC como voltaje de referencia para el ADC
	ADMUX |= (1<<REFS0);    
	ADMUX &= ~(1<<REFS1);

	// Resultado de la conversión en formato normal (10 bits: ADCL y ADCH)
	ADMUX &= ~(1<<ADLAR);   

	// Establece el prescaler en 128 (16 MHz / 128 = 125 kHz)
	ADCSRA |= (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0); 

	// Habilita el módulo ADC
	ADCSRA |= (1<<ADEN);    
}

uint16_t ADCRead(uint8_t canal){
	// Selecciona el canal ADC (entre 0 y 7), sin alterar los bits de referencia
	ADMUX = (ADMUX & 0xF8) | (canal & 0x07);    

	// Inicia la conversión
	ADCSRA |= (1<<ADSC);    

	// Espera a que la conversión finalice (el bit ADSC se limpia solo)
	while(ADCSRA & (1<<ADSC));    

	// Devuelve el valor digital de la conversión
	return ADC;  
}
