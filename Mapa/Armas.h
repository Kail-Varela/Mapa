#ifndef ARMAS_H
#define ARMAS_H

#include <string>
using namespace std;

class Arma {
public:
    string nombre;
    int dano;
    int precio;

    // Constructor por defecto
    Arma() : nombre(""), dano(0), precio(0) {}

    // Constructor con parámetros
    Arma(string _nombre, int _dano, int _precio)
        : nombre(_nombre), dano(_dano), precio(_precio) {
    }
};

#endif // ARMAS_H