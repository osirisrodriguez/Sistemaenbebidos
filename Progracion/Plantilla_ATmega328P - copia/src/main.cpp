/*   
    Nombre del proyecto:  Práctica 6 - Timer0 en Modo PWM con Corrección de Fase
    Fecha:                07/09/2026
    Grado y Grupo:        5oX
    Equipo de trabajo:    X
    Integrantes:          1.
                          2. 
                          3. 
                          4. 

  Descripción:
                Desarrollar programa en lenguaje AVR C para implementar el modo de operación 
                PWM con Corrección de Fase.
                1. Programar Modo PWM con Corrección de Fase con TOP = 0xFF (Modo 1)
                2. Conectar OCR0A al Generador de Formas de Onda en Modo No Invertido.
                3. Preescalador/Predivisor en 64
                4. Programar Ciclo de Trabajo al 33%.
                5. Calcular la frecuencia PWM resultante con estas condiciones.

                Implementar las rutinas de código necesarias para la operación del proyecto.

  Pruebas de operación adicionales:
              --------------------------------------------------------------------------------
                PO_1. Programar Modo PWM con Corrección de Fase con TOP en OCR0A (Modo 5)
                PO_2. Conectar OCR0B al Generador de Formas de Onda en Modo No Invertido.
                PO_3. Calcular valor TOP y Preescalador para una frecuencia PWM de 500 Hz. 
                PO_4. Programar Ciclo de Trabajo al 66%.
*/

#include <avr/io.h>




int main(void)
{

DDRD |= (1<<DDD6);
// 1. Programar Modo PWM con Corrección de Fase con TOP = 0xFF (Modo 1)
TCCR0A |= (1<<WGM00);
TCCR0A &= ~(1<<WGM01);
TCCR0B &= ~(1<<WGM02);
// 2. OC0A conectada del Generador de Formas de Onda Modo No Invertido
TCCR0A |= (1<<COM0A1);
// 3. Preescalador/Predivisor en 64
TCCR0B |= (1<<CS01 | 1<<CS00);
// 4. Ciclo de Trabajo al 33% 
OCR0A = 84; //=84.13


  while(1)
  { 

  }

  return 0;
}
