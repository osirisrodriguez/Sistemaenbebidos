/*   
    Nombre del proyecto:  Práctica 1 - Decodificador Hexadecimal a 7 segmentos
    Fecha:                27/08/2026
    Grado y Grupo:        5oB
    Equipo de trabajo:    X
    Integrantes:          1.
                          2. 
                          3. 
                          4. 

  Descripción:
                Desarrollar programa en lenguaje AVR C para decodificar las entradas de un DIPSwitch
                de cuatro posiciones y convertirlas a códigos que representen información Hexadecimal 
                en un display de 7 segmentos. 
                Los elementos y sus conexiones se muestran en el esquema del proyecto. 
                Implementar las rutinas de código necesarias para poner en operación el proyecto.

  Pruebas de operación adicionales:
                1. Cambiar display por la configuración complementaria.
                2. Adaptar rutina de lectura de los switches para lógica cmplementaria.

*/

#include <avr/io.h>
const uint8_t sevSegCode[16] = {0x3F, 0x06, 0x5B, 0x4F, 
                                0x66, 0x6D, 0x7D, 0x07, 
                                0x7F, 0x6F, 0x77, 0x7C,
                                0x39, 0x5E, 0x79, 0x71};

int main(void)
{
  // Configurar PD[7:0] como salida para el display de 7 segmentos
  DDRD = 0xFF;
  //PB[5:2] como entrada para el DIPSwitch
  DDRB &= (0x3C);
  //Activar pull-up en PB[5:2]
  PORTB |= 0x3C;
  while(1)
  {
    //leer el valor del DIPSwitch
    uint8_t switchVal = ((PINB & 0x3C) >> 2);
    PORTD =  sevSegCode[switchVal];

   
  }

  return 0;
}