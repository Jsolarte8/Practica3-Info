#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>

#include "rle.h"
#include "rotacion.h"
#include "xor_simple.h"
#include "lz78.h"

using namespace std;

string leerArchivo(const string& nombreArchivo) {
    ifstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        throw runtime_error("No se pudo abrir el archivo de entrada.");
    }

    string contenido = "";
    string linea;

    while (getline(archivo, linea)) {
        contenido += linea;
        if (!archivo.eof()) {
            contenido += '\n';
        }
    }

    archivo.close();
    return contenido;
}

void escribirArchivo(const string& nombreArchivo, const string& contenido) {
    ofstream archivo(nombreArchivo);

    if (!archivo.is_open()) {
        throw runtime_error("No se pudo crear el archivo de salida.");
    }

    archivo << contenido;
    archivo.close();
}

void imprimirBytes(const unsigned char* datos, int longitud) {
    for (int i = 0; i < longitud; i++) {
        cout << (int)datos[i] << " ";
    }
    cout << endl;
}

void procesarRLE(const string& textoOriginal, int rotaciones, unsigned char clave) {
    cout << "\nMetodo seleccionado: RLE\n";

    string comprimido = comprimirRLE(textoOriginal);
    int longitud = comprimido.size();

    unsigned char* datos = new unsigned char[longitud];

    for (int i = 0; i < longitud; i++) {
        datos[i] = (unsigned char)comprimido[i];
    }

    encriptarRotacion(datos, longitud, rotaciones);
    encriptarXOR(datos, longitud, clave);

    cout << "Datos encriptados: ";
    imprimirBytes(datos, longitud);

    desencriptarXOR(datos, longitud, clave);
    desencriptarRotacion(datos, longitud, rotaciones);

    string recuperadoComprimido = "";

    for (int i = 0; i < longitud; i++) {
        recuperadoComprimido += (char)datos[i];
    }

    string textoFinal = descomprimirRLE(recuperadoComprimido);

    escribirArchivo("salida.txt", textoFinal);

    cout << "Texto original:\n" << textoOriginal << endl;
    cout << "\nTexto comprimido:\n" << comprimido << endl;
    cout << "\nTexto final:\n" << textoFinal << endl;

    if (textoOriginal == textoFinal) {
        cout << "\nVerificacion: OK, el texto coincide.\n";
    } else {
        cout << "\nVerificacion: ERROR, el texto no coincide.\n";
    }

    delete[] datos;
}

void procesarLZ78(const string& textoOriginal, int rotaciones, unsigned char clave) {
    cout << "\nMetodo seleccionado: LZ78\n";

    int cantidadPares = 0;

    ParLZ78* pares = comprimirLZ78(textoOriginal.c_str(), textoOriginal.size(), cantidadPares);

    int longitudBytes = cantidadPares * 2;
    unsigned char* datos = new unsigned char[longitudBytes];

    for (int i = 0; i < cantidadPares; i++) {
        datos[i * 2] = (unsigned char)pares[i].indice;
        datos[i * 2 + 1] = (unsigned char)pares[i].caracter;
    }

    encriptarRotacion(datos, longitudBytes, rotaciones);
    encriptarXOR(datos, longitudBytes, clave);

    cout << "Datos encriptados: ";
    imprimirBytes(datos, longitudBytes);

    desencriptarXOR(datos, longitudBytes, clave);
    desencriptarRotacion(datos, longitudBytes, rotaciones);

    ParLZ78* paresRecuperados = new ParLZ78[cantidadPares];

    for (int i = 0; i < cantidadPares; i++) {
        paresRecuperados[i].indice = (int)datos[i * 2];
        paresRecuperados[i].caracter = (char)datos[i * 2 + 1];
    }

    int longitudSalida = 0;
    char* textoReconstruido = descomprimirLZ78(paresRecuperados, cantidadPares, longitudSalida);

    string textoFinal = "";

    for (int i = 0; i < longitudSalida; i++) {
        textoFinal += textoReconstruido[i];
    }

    escribirArchivo("salida.txt", textoFinal);

    cout << "Texto original:\n" << textoOriginal << endl;

    cout << "\nPares LZ78:\n";
    for (int i = 0; i < cantidadPares; i++) {
        cout << "(" << pares[i].indice << ", " << pares[i].caracter << ") ";
    }

    cout << "\n\nTexto final:\n" << textoFinal << endl;

    if (textoOriginal == textoFinal) {
        cout << "\nVerificacion: OK, el texto coincide.\n";
    } else {
        cout << "\nVerificacion: ERROR, el texto no coincide.\n";
    }

    delete[] pares;
    delete[] datos;
    delete[] paresRecuperados;
    delete[] textoReconstruido;
}

int main() {
    try {
        int opcion;
        int rotaciones;
        int claveEntera;
        string nombreArchivo;

        cout << "Ingrese el nombre del archivo de entrada: ";
        cin >> nombreArchivo;

        cout << "Seleccione metodo de compresion:\n";
        cout << "1. RLE\n";
        cout << "2. LZ78\n";
        cout << "Opcion: ";
        cin >> opcion;

        cout << "Ingrese numero de rotaciones entre 1 y 7: ";
        cin >> rotaciones;

        if (rotaciones <= 0 || rotaciones >= 8) {
            throw runtime_error("El numero de rotaciones debe estar entre 1 y 7.");
        }

        cout << "Ingrese clave XOR entre 0 y 255: ";
        cin >> claveEntera;

        if (claveEntera < 0 || claveEntera > 255) {
            throw runtime_error("La clave XOR debe estar entre 0 y 255.");
        }

        string textoOriginal = leerArchivo(nombreArchivo);
        unsigned char clave = (unsigned char)claveEntera;

        if (opcion == 1) {
            procesarRLE(textoOriginal, rotaciones, clave);
        } else if (opcion == 2) {
            procesarLZ78(textoOriginal, rotaciones, clave);
        } else {
            throw runtime_error("Opcion invalida.");
        }

        cout << "\nEl resultado fue guardado en salida.txt\n";

    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}