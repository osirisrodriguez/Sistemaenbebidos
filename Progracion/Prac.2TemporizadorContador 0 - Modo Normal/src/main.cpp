/*   
    Nombre del proyecto:  Práctica 2 - Timer0 en Modo Normal
    Fecha:                07/08/2026
    Grado y Grupo:        5oX
    Equipo de trabajo:    X
    Integrantes:          1.
                          2. /,
                          
                          3. 
                          4. 

  Descripción:
                Desarrollar programa en lenguaje AVR C para implementar el modo de operación 
                Normal en Timer 0.
                1. Programar operación de Timer 0 en Modo Normal (Modo 0).
                2. Configurar reloj interno con Preescalador/Predivisor en 64.
                3. TOP = MAX.
                4. Terminal OC0A desconectada del Generador de Formas de Onda.
                5. Identificar desbordamientos de Timer 0 por muestreo.
                6. Conmutar terminal PD6/OC0A
                7. Medir frecuencia de desbordamiento.
 
  Pruebas de operación adicionales:
              --------------------------------------------------------------------------------
                POA_1. Ajustar valor de precarga (TOP) en Timer 0 para conseguir una Ftov = 1.0 KHz
                POA_2. Conmutar PD6/OC0A en la rutina de muestreo de desbordamiento
                POA_3. Medir frecuencia de desbordamiento
              --------------------------------------------------------------------------------
                POB_1. Programar interrupciones por desbordamiento (ISR) de Timer 0.
                POB_2. Ajustar valor de precarga en la ISR para conseguir Ftov = 1.0 KHz
                POB_3. Conmutar PD6/OC0A en la ISR.
                POB_4. Medir frecuencia de desbordamiento.
*/

#include <avr/io.h>
#include <avr/interrupt.h>

int main(void)
{
// 1. Programar operación de Timer 0 en Modo Normal.
TCCR0A = 0x00; // Modo Normal
// 2. Configurar Preescalador/Predivisor en 64.
TCCR0B = 1<<CS01 | 1<<CS00; // Preescalador en 64
// 3. TOP = MAXOCR0A = 0xFF;
// 4. Terminal OC0A desconectada del Generador de Formas de Onda.
 // 4. Terminal OC0A desconectada del Generador de Formas de Onda
TCCR0A &= ~((1 << COM0A1) | (1 << COM0A0));// Desconectar OC0A
  

while(1)
  {
    // 5. Identificar desbordamientos de Timer 0 por muestreo.
if (TIFR0 & (1 << TOV0)) // Verificar si ocurrió un desbordamiento
    {
        TIFR0 |= (1 << TOV0); // Limpiar bandera de desbordamiento
        PIND = (1 << PD6); // Conmutar terminal PD6/OC0A
      }


// 6. Conmutar terminal PD6/OC0A para medir frecuencia de desbordamiento.

  }
  return 0;


}