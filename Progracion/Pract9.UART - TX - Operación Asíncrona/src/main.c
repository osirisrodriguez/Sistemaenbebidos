/************************************   
    Nombre del proyecto:  Práctica 9 - UART_TX_OpAsincrona
    Fecha:                05/11/2026
    Grado y Grupo:        5oX
    Equipo de trabajo:    X
    Integrantes:          1.
                          2. 
                          3. 
                          4. 
------------------------------------------------------------------------------------------------------------
  Descripción:
      Desarrollar programa en lenguaje AVR C para poner en funcionamiento la USART en modo asíncrono
      con 19200 8 N 1 como configuración de Trama.
      1. Implementar Macro con pase de parámetro para calcular el valor de UBRR.
          UBRR=(16,000,000/(16*19,200))-1= 51.0833
      2. Implementar función pública para inicializar la USART con pase de parámetros por valor 
         para configurar el BaudRate, en esta función:
        a. Encender/Activar la USART0
        b. Configurar terminales TX como salida y RX como entrada
        c. Configurar BaudRate para velocidad normal llamando la Macro con BaudRate como argumento.
        d. Configurar Velocidad Normal
        e. Habilitar Receptor y Transmisor de la USART
        f. Configurar modo asíncrono
        g. Configurar tamaño de caracter
        h. Configurar paridad
        i. Configurar final de trama
      3. Implementar función pública con paso de parámetros por referencia para transmitir una cadena 
        a. Desde esta, llamar a función para transmitir caracter por caracter.
      4. Implementar función privada con paso de parámetros por referencia para transmitir un caracter.
        a. Antes de enviar un nuevo caracter verificar que el buffer de transmisión se encuentra disponible.
------------------------------------------------------------------------------------------------------------
  Requisitos de la práctica:
      1. Archivos separados de main.c para la operación de la USART0:
          a. Archivo de definiciones   usart0.h
          b. Archivo de implementación usart0.c
      2. Simulación Virtual:
          a. Transmitir la cadena cada 2.0 segundos.
          b. Visualizar la impresión de la cadena en la terminal de Wokwi.
          c. Conectar analizador lógico para tomar al menos dos muestras 
          d. Visualizar el archivo VCD en PulseView activando el decodificador de protocolo UART.
      3. Prueba de operación Física:
          a. Programar la tarjeta Arduino Uno.
          b. Abrir terminal de Platformio en VSC.
          c. Observar la impresión de la cadena declarada en el programa.
*************************************/


#include <util/delay.h>
#include "usart0.h"


int main(void)
{
//  char cadena[] = "Hola Terminal Serie desde la USART!\r\n";
  const char *cadena = "Hola Terminal Serie desde la USART!\r\n";

  //Inicializar la USART en modo asíncrono. 19200 8 N 1
  usart0_init(19200UL); 

  while(1)
  { 
    //Transmitir la cadena cada 2.0 segundos
    usart0_transmit_string(cadena);
    _delay_ms(2000);
  }

  return 0;
}