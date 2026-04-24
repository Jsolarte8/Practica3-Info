#include "rotacion.h"
#include <stdexcept>

unsigned char rotarIzquierda(unsigned char byte, int n) {
    if (n < 0 || n > 7) {
        throw std::runtime_error("Rotacion invalida.");
    }

    if (n == 0) return byte;

    return (unsigned char)((byte << n) | (byte >> (8 - n)));
}

unsigned char rotarDerecha(unsigned char byte, int n) {
    if (n < 0 || n > 7) {
        throw std::runtime_error("Rotacion invalida.");
    }

    if (n == 0) return byte;

    return (unsigned char)((byte >> n) | (byte << (8 - n)));
}

void encriptarRotacion(unsigned char* datos, int longitud, int n) {
    if (datos == nullptr && longitud > 0) {
        throw std::runtime_error("Datos nulos.");
    }

    for (int i = 0; i < longitud; i++) {
        datos[i] = rotarIzquierda(datos[i], n);
    }
}

void desencriptarRotacion(unsigned char* datos, int longitud, int n) {
    if (datos == nullptr && longitud > 0) {
        throw std::runtime_error("Datos nulos.");
    }

    for (int i = 0; i < longitud; i++) {
        datos[i] = rotarDerecha(datos[i], n);
    }
}