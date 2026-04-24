#include "rle.h"
#include <stdexcept>
#include <cctype>

std::string comprimirRLE(const std::string& texto) {
    if (texto.empty()) return "";

    std::string comprimido = "";
    int contador = 1;

    for (size_t i = 1; i <= texto.size(); i++) {
        if (i < texto.size() && texto[i] == texto[i - 1]) {
            contador++;
        } else {
            comprimido += std::to_string(contador);
            comprimido += "#";
            comprimido += texto[i - 1];
            contador = 1;
        }
    }

    return comprimido;
}

std::string descomprimirRLE(const std::string& comprimido) {
    std::string texto = "";
    int i = 0;

    while (i < (int)comprimido.size()) {
        if (!std::isdigit((unsigned char)comprimido[i])) {
            throw std::runtime_error("Formato RLE invalido.");
        }

        int cantidad = 0;

        while (i < (int)comprimido.size() && std::isdigit((unsigned char)comprimido[i])) {
            cantidad = cantidad * 10 + (comprimido[i] - '0');
            i++;
        }

        if (i >= (int)comprimido.size() || comprimido[i] != '#') {
            throw std::runtime_error("Formato RLE invalido: falta separador.");
        }

        i++;

        if (i >= (int)comprimido.size()) {
            throw std::runtime_error("Formato RLE invalido: falta caracter.");
        }

        char c = comprimido[i];
        i++;

        for (int j = 0; j < cantidad; j++) {
            texto += c;
        }
    }

    return texto;
}