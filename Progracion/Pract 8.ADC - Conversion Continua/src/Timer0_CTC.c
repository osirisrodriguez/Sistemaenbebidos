#include "Timer0_CTC.h"

/* Definición/Implementación de la Función de Inicio de Timer 0 */
void timer0_ctc_init(void)
{
    // Configurar Timer 0 en Modo CTC (WGM01 = 1, WGM00 = 0)
    TCCR0A |= (1 << WGM01);
    TCCR0A &= ~(1 << WGM00);
    TCCR0B &= ~(1 << WGM02);

    // Valor TOP para Fctc = 125 Hz
    OCR0A = 124;

   // Requisito 2a (WokWi): Habilitar permiso de interrupción por comparación A
    TIMSK0 |= (1 << OCIE0A);

    // Configurar Preescalador N = 1024 (CS02 = 1, CS01 = 0, CS00 = 1)
    TCCR0B |= (1 << CS02) | (1 << CS00);
    TCCR0B &= ~(1 << CS01);

}