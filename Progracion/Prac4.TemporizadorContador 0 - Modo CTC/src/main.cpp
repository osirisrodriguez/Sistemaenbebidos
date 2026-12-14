/*   
    Nombre del proyecto:  Práctica 4 - Timer0 en Modo CTC
    Fecha:                07/08/2026
    Grado y Grupo:        5oX
    Equipo de trabajo:    X
    Integrantes:          1.
                          2. 
                          3. 
                          4. 

  Descripción:
                Desarrollar programa en lenguaje AVR C para implementar el modo de operación CTC
                (Clear Timer on Compare match) en Timer 0.
                1. Preescalador/Predivisor en 256
                2. Programar Modo de operación CTC
                3. Conectar OC0A al Generador de Formas de Onda
                4. Conmutar terminal PD6/OC0A en Coincidencia por Comparación
                5. Calcular valor TOP para la comparación y conseguir una Frecuencia de 
                   Comparación Fctc = 250 Hz

                Implementar las rutinas de código necesarias para la operación del proyecto.

  Pruebas de operación adicionales:
              --------------------------------------------------------------------------------
                POA_1. Ajustar valor de precarga (TOP) en Timer para conseguir una Frecuencia de 
                Forma de Onda Fwg = 250 Hz.
*/

#include <avr/io.h>


int main(void)
{
DDRD |= (1<<DDD6);
  // 1. Preescalador/Predivisor en 256  
TCCR0B |= (1<<CS02);
// 2. Programar Modo de operación CTC
TCCR0A &= ~(1<<WGM00);
TCCR0A |= (1<<WGM01);
TCCR0B &= ~( 1<<WGM02 );
// 3 y 4. Conectar OC0A al Generador de Formas de Onda & Conmutar terminal PD6/OC0A en Coincidencia por Comparación
TCCR0A|= (1<<COM0A0); 
TCCR0A &= ~(1<<COM0A1);
// 5. Valor TOP en OCR0A para conseguir una Fctc = 250 Hz
OCR0A = 0xF9; //249
  while(1)
  {

  }

  return 0;
}
