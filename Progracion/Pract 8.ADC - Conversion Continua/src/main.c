/**********************************************************************************************************   
    Nombre del proyecto:  Práctica 8 - ADC Conversión Continua
    Fecha:                30/09/2026
    Grado y Grupo:        5oB
    Equipo de trabajo:    4
    Integrantes:          1.Cruz Quiroz Christy Mariana
                          2.Rodriguez Cortes Cristian Osiris 
                          3.Flores Villalvazo Francisco Maximiliano 
                          4.Guzman Ramirez Alberto Alexander
------------------------------------------------------------------------------------------------------------
  Descripción:
      Desarrollar programa en lenguaje AVR C para implementar el modo de Conversión AD Continua
      utilizando coincidencia por comparación de Timer 0 como fuente de activación.
      1. Activar el Convertidor AD. 
      2. Programar operación del ADC para el modo de Conversión Continua.
      3. Configurar Preescalador para conseguir conversiones a máxima resolución.
        a. Seleccionar como señal de activación la Coincidencia en Comparación A de Timer 0
        b. Configurar Timer 0 en Modo CTC con Fctc = 125 Hz.                
      4. Seleccionar AVcc como referencia de voltaje para la conversión.
      5. Configurar resultado de la conversión alineado a la derecha.
      6. Seleccionar canal 5 como entrada de voltaje analógico. 
      7. Desactivar función de entrada digital para el canal 5.
      8. Configurar interrupciones por final de conversión AD.
      9. Iniciar primera conversión.
      10. En la Rutina de Servicio a Interrupción (ISR):
          a. Presentar señal conmutada en PB3 para depurar actividad de conversión AD.
          b. Presentar resultado de 10 bits en los puertos D (8 LSB) y B (2 MSB) sin afectar 
             la señal de depuración anterior.
          c. Desactivar señal causa de la conversión contínua.
------------------------------------------------------------------------------------------------------------
  Requisitos de la práctica:
      1. Configuración de Timer0 en modo CTC en archivos separados de main.c
          a. Archivo de definiciones   Timer0_CTC.h
          b. Archivo de implementación Timer0_CTC.c
          c. Calcular valor TOP y Prescalador necesarios para conseguir Fctc = 125 Hz.
      2. Para que la simulación funcione en WokWi:
          a. Habilitar permiso de interrupciones por comparación A de Timer0
***********************************************************************************************************/

#include <avr/io.h>
//#include "adcInit.c"
#include "Timer0_CTC.h"


int main(void)
{
  DDRD |= (1<<PD7 | 1<<PD6 | 1<<PD5 | 1<<PD4 | 1<<PD3 | 1<<PD2 | 1<<PD1 | 1<<PD0);
  DDRB |= (1<<PB1 | 1<<PB0  | 1<<PB3);
  // 1. Activar el Convertidor AD.
  ADCSRA |= (1<<ADEN);
  // 2. Programar operación del ADC para el modo de Conversión Continua.
  ADCSRA |= (1<<ADATE);
  //3. Configurar Preescalador para conseguir conversiones a máxima resolución.
  ADCSRA |= (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0);
    //a. Seleccionar como señal de activación la Coincidencia en Comparación A de Timer 0
    ADCSRB |= (1<<ADTS1 | 1<<ADTS0);
    ADCSRB &= ~(1<<ADTS2);

  //4. Seleccionar AVcc como referencia de voltaje para la conversión.
  ADMUX |= (1<<REFS0);
  ADMUX &= ~(1<<REFS1);
  //5. Configurar resultado de la conversión alineado a la derecha.
  ADMUX &= ~(1<<ADLAR);
  //6. Seleccionar canal 5 como entrada de voltaje analógico.
  ADMUX &= ~(1<<MUX3 | 1<<MUX1 );
  ADMUX |= (1<<MUX2) | (1<<MUX0);
  //7. Desactivar función de entrada digital para el canal 5.
  DIDR0 |= (1<<ADC5D); 
  //8. Configurar interrupciones por final de conversión AD.
  ADCSRA |= (1<<ADIE);


  sei();

  timer0_ctc_init();

  //9. Iniciar nueva conversión.
  ADCSRA |= (1<<ADSC);
  
  while(1)
  { 

  }

  return 0;
}

//10. En la Rutina de Servicio a Interrupción (ISR):
  ISR(ADC_vect) {
    PORTD = ADCL;
    PORTB |= ADCH & 0x03;
    PORTB &= ADCH | 0xFC;
    PINB |= (1<<PINB3);
    //c. Desactivar señal causa de la conversión contínua.
    TIFR0 |= (1<<OCF0A);
  }