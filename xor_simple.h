#ifndef XOR_SIMPLE_H
#define XOR_SIMPLE_H

unsigned char aplicarXORByte(unsigned char byte, unsigned char clave);

void encriptarXOR(unsigned char* datos, int longitud, unsigned char clave);
void desencriptarXOR(unsigned char* datos, int longitud, unsigned char clave);

#endif