#include "xor_simple.h"
#include <stdexcept>

unsigned char aplicarXORByte(unsigned char byte, unsigned char clave) {
    return (unsigned char)(byte ^ clave);
}

void encriptarXOR(unsigned char* datos, int longitud, unsigned char clave) {
    if (datos == nullptr && longitud > 0) {
        throw std::runtime_error("Datos nulos.");
    }

    for (int i = 0; i < longitud; i++) {
        datos[i] = aplicarXORByte(datos[i], clave);
    }
}

void desencriptarXOR(unsigned char* datos, int longitud, unsigned char clave) {
    if (datos == nullptr && longitud > 0) {
        throw std::runtime_error("Datos nulos.");
    }

    for (int i = 0; i < longitud; i++) {
        datos[i] = aplicarXORByte(datos[i], clave);
    }
}