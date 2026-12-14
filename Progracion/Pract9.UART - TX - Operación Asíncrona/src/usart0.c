#include <avr/io.h>
#include "usart0.h"

/******************** Macro para el cálculo de UBRR *********************/
//1. Implementar Macro con pase de parámetro para calcular el valor de UBRR. UBRR=51.
#define BAUD_RATE_1X(BPS) ((F_CPU / (BPS * 16UL)) - 1UL)    // UBRR para velocidad Normal
#define BAUD_RATE_2X(BPS) ((F_CPU / (BPS *  8UL)) - 1UL)    // UBRR para velocidad Doble

/********* 4. Función Prototipo Privada para transmitir un caracter ********/
static void usart0_transmit_char(const char *caracter);


/***2.  Implementación de Función de Inicio de la UART en modo asíncrono ***/
//19200 8 N 1
void usart0_init(const uint32_t baudRate)
{
    uint16_t ubrr = (uint16_t)BAUD_RATE_1X(baudRate);

    //a. Encender/Activar la USART0
    PRR &= ~(1 << PRUSART0);

    //b. Configurar terminales TX (PD1) como salida y RX (PD0)como entrada
    DDRD |= (1 << DDD1);
    DDRD &= ~(1 << DDD0);

    //c. Configurar BaudRate para velocidad normal llamando la Macro con BaudRate como argumento
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;

    //d. Configurar Velocidad Normal
    UCSR0A = 0;

    //e. Habilitar Receptor y Transmisor de la USART
    UCSR0B |= (1 << RXEN0) | (1 << TXEN0);

    //f. Configurar modo asíncrono
    UCSR0C &= ~((1 << UMSEL01) | (1 << UMSEL00));
    UCSR0C &= ~(1 << UCPOL0);

    //g. Configurar tamaño de caracter. 8 bits
    UCSR0C |= (1 << UCSZ01) | (1 << UCSZ00);
    UCSR0B &= ~(1 << UCSZ02);
    
    //h. Configurar paridad. N
    UCSR0C &= ~((1 << UPM01) | (1 << UPM00));

    //i. Configurar final de trama (1)
    UCSR0C &= ~(1 << USBS0);

}


/**** 3. Implementación de Función para transmitir una cadena completa ****/
void usart0_transmit_string(const char *cadena)
{
    while (*cadena != '\0')             
    {
        //a. Desde esta, llamar a función para transmitir caracter por caracter.
        usart0_transmit_char(cadena);
        cadena++;  
    }
}


/***** 4. Implementación de Función para transmitir un solo caracter ******/
static void usart0_transmit_char(const char *caracter)
{
    //a. Antes de enviar un nuevo caracter verificar que el buffer de transmisión se encuentra disponible.
    while (!(UCSR0A & (1 << UDRE0)))
    {
        ;
    }

    UDR0 = *caracter; 
}