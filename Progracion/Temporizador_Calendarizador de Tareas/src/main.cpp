/*   
    Nombre del proyecto:  Práctica 3 - Timer0 como Calendarizador de Tareas
    Fecha:                16/09/2026
    Grado y Grupo:        5oB
    Equipo de trabajo:    4
    Integrantes:          1.Cruz Quiroz Christy Mariana 
                          2.Rodriguez Cortes Cristian Osiris 
                          3.Flores Villalvazo Francisco Maximiliano 
                          4. Guzman Ramirez Alberto Alexander

  Descripción:
              Desarrollar programa en lenguaje AVR C para implementar un calendarizador de tareas.
                1. Programar Timer 0 en modo normal
                2. Calcular valor TOP y Predivisor para conseguir Ttov = 1.0 mS
                3. Configurar interrupciones por desbordamiento de Timer 0.
                4. Registrar tiempo transcurrido en milisegundos.
                5. Controlar de formas individual el parpadeo de los siguientes tres LEDs (tareas):
                  a). Rojo en PB0 a una Fwg de 2.5 Hz
                  b). Amarillo en PB1 a una Fwg de 5.0 Hz
                  c). Verde en PB2 a una Fwg de 10.0 Hz
                6. Observar el comportamiento del sistema midiendo la frecuencia de las tres terminales 
                   con el analizador lógico virtual.
               Implementar las rutinas de código necesarias para la operación del proyecto.

  Pruebas de operación adicionales:
              --------------------------------------------------------------------------------
*/

#include <avr/io.h>
#include <avr/interrupt.h>

#define LED_ROJO_TIME 200
#define LED_AMARILLO_TIME 100
#define LED_VERDE_TIME 50 

uint8_t ledRojo = 0;
uint8_t ledAmarillo = 0; 
uint8_t ledVerde = 0;

int main(void)
{
DDRB |= (1<<DDB0 | 1<<DDB1 | 1<<DDB2);

// 1. Programar operación de Timer 0 en Modo Normal
TCCR0A &= ~( 1<<WGM01 | 1<<WGM00 );
TCCR0B &= ~( 1<<WGM02 );
// 2. Calcular Predivisor y valor TOP para conseguir Ftov = 1.0 kHz
// Preescalador/Predivisor en 64.
TCCR0B |= (1<<CS01 | 1<<CS00);
// 3. Configurar interrupciones por desbordamiento de Timer 0.
TIMSK0 |= (1<<TOIE0);
sei();
  while(1)
  {
  if(ledVerde >= LED_VERDE_TIME){
    PINB |= (1<<PINB2);
    ledVerde=0;
  }

  if(ledAmarillo >= LED_AMARILLO_TIME){
    PINB |= (1<<PINB1);
    ledAmarillo=0;
  }
  
  if(ledRojo >= LED_ROJO_TIME){
    PINB |= (1<<PINB0);
    ledRojo=0;
  }

  }

  return 0;
}

ISR(TIMER0_OVF_vect){
  TCNT0 = 0x06;
  ledVerde++ ;
  ledAmarillo++ ;
  ledRojo++ ;
}
// Rutina de Servicio a Interrupción (ISR)