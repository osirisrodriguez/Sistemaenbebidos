#ifndef _USART0_H
#define _USART0_H


#include <avr/io.h>


/* Función Prototipo Pública para inicializar de la UART en modo síncrono */
void usart0_init(const uint32_t baudrate);

/*  Función Prototipo Pública para transmitir una cadena de caracteres  */
void USART_TransmitString(char *cadena);


#endif