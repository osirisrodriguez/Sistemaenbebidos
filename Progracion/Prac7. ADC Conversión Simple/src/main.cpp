/*************************************   
    Nombre del proyecto:  Práctica 7 - ADC Conversión Simple
    Fecha:                30/09/2026
    Grado y Grupo:        5oB
    Equipo de trabajo:    4
    Integrantes:          1.
                          2. 
                          3. 
                          4. 
------------------------------------------------------------------------------------------------------------
  Descripción:
      Desarrollar programa en lenguaje AVR C para implementar el modo 
      de conversión AD simple.
      1. Activar Convertidor AD.
      2. Programar operación de ADC para el modo de conversión simple. 
      3. Configurar Preescalador para conversiones a máxima resolución.
      4. Seleccionar AVcc como referencia de voltaje para la conversión.
      5. Configurar resultado de la conversión alineado a la derecha.
      6. Seleccionar canal 3 como entrada de voltaje analógico. 
      7. Desactivar función de entrada digital para el canal 3.
      8. Iniciar la primera conversión.
      9. Identificar final de conversión por muestreo para:
        a. Presentar resultado de 10 bits en los puertos D (8 LSB) y B (2 MSB).
        b. Iniciar una nueva conversión simple.
      Implementar las rutinas de código necesarias para la operación del proyecto.
------------------------------------------------------------------------------------------------------------
  Pruebas de operación adicionales:
        POA_1. Implementar interrupciones por final de conversión
        POA_2. Presentar resultado de 10 bits en los puertos D y B.
        POA_3. Iniciar una nueva conversión simple en la ISR.
*************************************        
if(ADCSRA & (1<<ADIF)){
    //a. Presentar resultado de 10 bits en los puertos D (8 LSB) y B (2 MSB).
      PORTD = ADCL;
      PORTB = ADCH;
    //b. Iniciar una nueva conversión simple.
      ADCSRA |= (1<<ADIF);
      ADCSRA |= (1<<ADSC);
    }
*/
#include <avr/io.h>
#include <avr/interrupt.h>

int main(void){

DDRD |= (1<<PD7 | 1<<PD6 | 1<<PD5 | 1<<PD4 | 1<<PD3 | 1<<PD2 | 1<<PD1 | 1<<PD0);
DDRB |= (1<<PB1 | 1<<PB0);

//1. Activar Convertidor AD.
ADCSRA |= (1<<ADEN);
//2. Programar operación de ADC para el modo de conversión simple. 
ADCSRA |= (1<<ADSC);
//3. Configurar Preescalador para conversiones a máxima resolución.
ADCSRA |= (1<<ADPS2) | (1<<ADPS1) | (1<<ADPS0);
//4. Seleccionar AVcc como referencia de voltaje para la conversión.
ADMUX |= (1<<REFS0);
ADMUX &= ~(1<<REFS1);
//5. Configurar resultado de la conversión alineado a la derecha.
ADMUX &= ~(1<<ADLAR);
//6. Seleccionar canal 3 como entrada de voltaje analógico. 
ADMUX |= (1<<MUX1) | (1<<MUX0);
ADMUX &= ~(1<<MUX3 | 1<<MUX2);
//7. Desactivar función de entrada digital para el canal 3.
DIDR0 |= (1<<ADC3D);
//8. Iniciar la primera conversión.(YA ESTABA)

//POA_1. Implementar interrupciones por final de conversión
ADCSRA |= (1 << ADIE);
sei();

//9. Identificar final de conversión por muestreo para:
  while(1)
  { 
    
  }
  
  return 0;
}

//POA_2. Presentar resultado de 10 bits en los puertos D y B.
ISR(ADC_vect) {
    PORTD = ADCL;
    PORTB = ADCH;
    //POA_3. Iniciar una nueva conversión simple en la ISR.
    ADCSRA |= (1 << ADSC);
}