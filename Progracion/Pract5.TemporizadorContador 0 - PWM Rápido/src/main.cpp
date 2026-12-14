/*   
    Nombre del proyecto:  Práctica 5 - Timer0 en Modo PWM Rápido
    Fecha:                07/08/2026
    Grado y Grupo:        5oB
    Equipo de trabajo:    4
    Integrantes:          1.Cruz Quiroz Christy Mariana
                          2.Rodriguez Cortes Cristian Osiris 
                          3.Flores Villalvazo Francisco Maximiliano 
                          4. Guzman Ramirez Alberto Alexander 

  Descripción:
                Desarrollar programa en lenguaje AVR C para implementar el modo de operación 
                PWM Rápido con Timer 0.
                1. Programar Modo PWM Rápido con TOP = 0xFF
                2. Conectar OCR0A al Generador de Formas de Onda en Modo No Invertido.
                3. Preescalador/Predivisor en 64
                4. Programar Ciclo de Trabajo al 25%.
                5. Calcular la frecuencia PWM resultante con estas condiciones.
                6. Comprobar Frecuencia y ciclo de trabajo con analizador lógico virtual.

                Implementar las rutinas de código necesarias para la operación del proyecto.

  Pruebas de operación adicionales:
              --------------------------------------------------------------------------------
                PO_1. Programar Modo PWM Rápido con TOP en OCR0A (Modo 7)
                PO_2. Conectar OCR0B al Generador de Formas de Onda en Modo No Invertido.
                PO_3. Calcular valor TOP y Preescalaador para una frecuencia PWM de 250.0 Hz. 
                PO_4. Programar Ciclo de Trabajo al 75%.
                PO_5. Comprobar Frecuencia y ciclo de trabajo con analizador lógico virtual.
*/

#include <avr/io.h>


int main(void)
{
// 1. Programar Modo PWM Rápido con TOP = 0xFF (Modo 3)

// 2. Terminal OC0A conectada del Generador de Formas de Onda Modo No Invertido

// 3. Preescalador/Predivisor en 64

// 4. Ciclo de trabajo al 25%


  while(1)
  { 
      
  }

  return 0;
}
