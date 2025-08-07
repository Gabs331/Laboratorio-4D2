/*
 * Lab4Ds.c
 *
 * Created: 1/08/2025 09:04:40
 * Author : pyocm
 */ 


#define F_CPU 16000000 // Definición de la frecuencia del sistema: 16 MHz

#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "I2C/I2C.h"

// Definiciones y variables globales
#define SlaveAddress 0x30  // Dirección I2C del esclavo

uint8_t buffer = 0;
uint8_t contador4bits = 0;  // Contador de 4 bits para el Jugador 1

void initPorts(void);
void setup(void);

//******************************************************************


int main(void)
{
    
	initPorts();             // Configuración inicial de los puertos
	setup();                 // Configuración de interrupciones
	I2C_Slave_Init(SlaveAddress);  // Inicialización como esclavo I2C
	
	sei(); // Habilita las interrupciones globales
	
    while (1) 
    {
	    // Bucle principal vacío, espera interrupciones
    }
}

// Rutina de interrupción para eventos TWI (I2C)
ISR(TWI_vect){
	
	uint8_t estado;
	estado = TWSR & 0xFC;  // Lee y enmascara el estado de TWI
	switch (estado){
		case 0x60: // Dirección propia + escritura recibida
		case 0x70: // Dirección general + escritura recibida
			TWCR |= (1 << TWINT);  // Limpia bandera de interrupción
			break;
		case 0x80: // Datos recibidos con dirección propia
		case 0x90: // Datos recibidos con dirección general
			buffer = TWDR;         // Guarda el dato recibido
			TWCR |= (1 << TWINT);  // Limpia bandera de interrupción			
			break;
		case 0xA8: // Dirección propia + solicitud de lectura
		case 0xB8: // Maestro sigue solicitando datos
			TWDR = contador4bits; // Envía el valor del contador
			TWCR = (1 << TWEN) | (1 << TWIE) | (1 << TWINT) | (1 << TWEA); // Habilita respuesta
 			break;
		default: // Cualquier otro estado (error, etc.)
			TWCR |= (1 << TWINT) | (1 << TWSTO); // Limpia errores y libera bus
			break;
	}
	
}

// Configuración de pines de entrada/salida
void initPorts(void){
	// Pines de salida (LEDs u otros elementos de control)
	DDRC |= (1 << DDC1) | (1 << DDC2) | (1 << DDC3);
	DDRD |= (1 << DDD2) | (1 << DDD3) | (1 << DDD4) | (1 << DDD5) | (1 << DDD6);
	PORTD = 0; // Inicializa puerto D en 0
	DDRB |= (1 << DDB5); // PB5 como salida
}

// Configuración de interrupciones externas y estado inicial
void setup(void){
	
	cli(); // Desactiva interrupciones globales temporalmente
		
	// Inicializa puerto B en bajo
	PORTB = 0;
	
	// Configura PD2 y PD3 como entradas con resistencia pull-up
	DDRD &= ~(1 << PIND2) | ~(1 << PIND3);
	PORTD |= (1 << PIND2) | (1 << PIND3);
	
	// Habilita interrupciones en puerto D para PD2 y PD3
	PCICR |= (1 << PCIE2); // Habilita interrupciones por cambio de pin en PORTD
	PCMSK2 |= (1 << PCINT18) | (1 << PCINT19); // Específicamente en PD2 y PD3

	sei(); // Reactiva interrupciones globales
		
}

// Interrupción por cambio de pin en PD2 o PD3
ISR(PCINT2_vect){
	
	if (!(PIND & (1 << PIND2))) {  // Si PD2 está en bajo
		if (contador4bits <= 14){
			contador4bits++;      // Incrementa el contador
			_delay_ms(250);       // Espera para evitar rebotes
			PORTB = contador4bits; // Muestra el valor en el puerto B
		}
				
	}
	else if (!(PIND & (1 << PIND3))) { // Si PD3 está en bajo
		if (contador4bits >= 1){
			contador4bits--;      // Decrementa el contador
			_delay_ms(250);       // Espera para evitar rebotes
			PORTB = contador4bits; // Muestra el valor en el puerto B
		}
		
	}
}
