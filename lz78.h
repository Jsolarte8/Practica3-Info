#ifndef LZ78_H
#define LZ78_H

struct ParLZ78 {
    int indice;
    char caracter;
};

ParLZ78* comprimirLZ78(const char* texto, int longitud, int& cantidadPares);
char* descomprimirLZ78(ParLZ78* pares, int cantidadPares, int& longitudSalida);

#endif