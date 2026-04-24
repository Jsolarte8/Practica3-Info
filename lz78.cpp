#include "lz78.h"
#include <stdexcept>

struct EntradaDiccionario {
    int prefijo;
    char caracter;
};

bool coincideFrase(EntradaDiccionario* diccionario, int indice, const char* texto, int pos, int longitud) {
    char temp[1000];
    int tam = 0;

    while (indice != 0) {
        temp[tam++] = diccionario[indice].caracter;
        indice = diccionario[indice].prefijo;
    }

    for (int i = 0; i < tam / 2; i++) {
        char aux = temp[i];
        temp[i] = temp[tam - 1 - i];
        temp[tam - 1 - i] = aux;
    }

    if (pos + tam > longitud) return false;

    for (int i = 0; i < tam; i++) {
        if (temp[i] != texto[pos + i]) return false;
    }

    return true;
}

int longitudFrase(EntradaDiccionario* diccionario, int indice) {
    int tam = 0;

    while (indice != 0) {
        tam++;
        indice = diccionario[indice].prefijo;
    }

    return tam;
}

ParLZ78* comprimirLZ78(const char* texto, int longitud, int& cantidadPares) {
    if (texto == nullptr && longitud > 0) {
        throw std::runtime_error("Texto nulo.");
    }

    EntradaDiccionario* diccionario = new EntradaDiccionario[longitud + 1];
    ParLZ78* pares = new ParLZ78[longitud];

    int tamDic = 0;
    cantidadPares = 0;
    int pos = 0;

    while (pos < longitud) {
        int mejorIndice = 0;
        int mejorLongitud = 0;

        for (int i = 1; i <= tamDic; i++) {
            int tam = longitudFrase(diccionario, i);

            if (tam > mejorLongitud && coincideFrase(diccionario, i, texto, pos, longitud)) {
                mejorIndice = i;
                mejorLongitud = tam;
            }
        }

        if (pos + mejorLongitud < longitud) {
            char nuevoCaracter = texto[pos + mejorLongitud];

            pares[cantidadPares].indice = mejorIndice;
            pares[cantidadPares].caracter = nuevoCaracter;
            cantidadPares++;

            tamDic++;
            diccionario[tamDic].prefijo = mejorIndice;
            diccionario[tamDic].caracter = nuevoCaracter;

            pos += mejorLongitud + 1;
        } else {
            break;
        }
    }

    delete[] diccionario;
    return pares;
}

char* descomprimirLZ78(ParLZ78* pares, int cantidadPares, int& longitudSalida) {
    if (pares == nullptr && cantidadPares > 0) {
        throw std::runtime_error("Pares LZ78 nulos.");
    }

    EntradaDiccionario* diccionario = new EntradaDiccionario[cantidadPares + 1];
    char* salida = new char[cantidadPares * 100 + 1];

    int tamDic = 0;
    longitudSalida = 0;

    for (int i = 0; i < cantidadPares; i++) {
        int indice = pares[i].indice;
        char caracter = pares[i].caracter;

        char temp[1000];
        int tam = 0;

        int actual = indice;
        while (actual != 0) {
            temp[tam++] = diccionario[actual].caracter;
            actual = diccionario[actual].prefijo;
        }

        for (int j = tam - 1; j >= 0; j--) {
            salida[longitudSalida++] = temp[j];
        }

        salida[longitudSalida++] = caracter;

        tamDic++;
        diccionario[tamDic].prefijo = indice;
        diccionario[tamDic].caracter = caracter;
    }

    salida[longitudSalida] = '\0';

    delete[] diccionario;
    return salida;
}