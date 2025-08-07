/*
 * Laboratorio4DM.c
 *
 * Created: 1/08/2025 10:49:15
 * Author : Paola Gabriela Yoc Moreira
 *
 * Universidad del Valle de Guatemala
 * Electrónica Digital 2
 * Laboratorio 4: Comunicación I2C con 2 esclavos
 * Dispositivo: ATmega328P
 */

#define F_CPU 16000000
#include <avr/io.h>
#include <util/delay.h>
#include "LCD_8b/LCD_8b.h"
#include "I2C/I2C.h"

// Direcciones I2C de los esclavos
#define slave_1 0x30
#define slave_2 0x40

// Variables
uint8_t direccion;
uint8_t temp;
uint8_t bufferI2C;
uint8_t bufferI2C_2;

uint8_t valorI2C = 1;
uint8_t valorI2C_2 = 4;

int main(void)
{
	initLCD8();
	I2C_Master_Init(100000, 1); // Inicializa I2C a 100kHz con prescaler 1
	
	while (1)
	{
		// Mostrar valores en pantalla
		LCD8_Set_Cursor(0, 0);
		LCD8_Write_String("1. Cont: ");
		LCD8_Variable_U(valorI2C);
		LCD8_Write_Char(' ');
		
		LCD8_Set_Cursor(0, 1);
		LCD8_Write_String(" 2. ADC: ");
		LCD8_Variable_U(valorI2C_2);
		LCD8_Write_String("  ");

		//---------------- Leer del esclavo 1 ----------------
		I2C_Master_Start();
		bufferI2C = slave_1 << 1; // Dirección + escritura
		temp = I2C_Master_Write(bufferI2C);
		
		if(temp == 1){
			I2C_Master_Write('R'); // Enviar comando para pedir dato
		}
		I2C_Master_Stop();
		_delay_ms(10);

		I2C_Master_Start();
		bufferI2C = (slave_1 << 1) | 1; // Dirección + lectura
		temp = I2C_Master_Write(bufferI2C);
		
		if(temp == 1){
			TWCR = (1 << TWINT) | (1 << TWEN); // Leer sin ACK
			while (!(TWCR & (1 << TWINT)));
			valorI2C = TWDR;
		}
		I2C_Master_Stop();
		_delay_ms(10);

		//---------------- Leer del esclavo 2 ----------------
		I2C_Master_Start();
		bufferI2C_2 = slave_2 << 1; // Dirección + escritura
		temp = I2C_Master_Write(bufferI2C_2);
		
		if(temp == 1){
			I2C_Master_Write('L'); // Enviar comando para pedir ADC
		}
		I2C_Master_Stop();
		_delay_ms(10);

		I2C_Master_Start();
		bufferI2C_2 = (slave_2 << 1) | 1; // Dirección + lectura
		temp = I2C_Master_Write(bufferI2C_2);
		
		if(temp == 1){
			TWCR = (1 << TWINT) | (1 << TWEN); // Leer sin ACK
			while (!(TWCR & (1 << TWINT)));
			valorI2C_2 = TWDR;
		}
		I2C_Master_Stop();
		_delay_ms(10);
	}
}
