#ifndef ROTACION_H
#define ROTACION_H

unsigned char rotarIzquierda(unsigned char byte, int n);
unsigned char rotarDerecha(unsigned char byte, int n);

void encriptarRotacion(unsigned char* datos, int longitud, int n);
void desencriptarRotacion(unsigned char* datos, int longitud, int n);

#endif