#ifndef ALIADOS_H
#define ALIADOS_H



#include <string>
#include <iostream>
#include <vector>
#include "Armas.h"


using namespace std;

class Companero {
private:
    string nombre;
    int vida;
    int dano;
    Arma arma;

public:

    Companero(string nombre, int vida, int dano, Arma arma)
        : nombre(nombre), vida(vida), dano(dano), arma(arma) {
    };

    string getNombre() const { return nombre; }
    int getVida() const { return vida; }
    int getDano() const { return dano + arma.dano; }
    Arma getArma() const { return arma; }

    void equiparArma(const Arma& nuevaArma) {
        arma = nuevaArma;
        cout << nombre << " ha equipado " << arma.nombre << " (Daño: " << arma.dano << ")" << endl;
    }

    void desequiparArma() {
        arma = Arma("Sin arma", 0, 0);
        cout << nombre << " ha desequipado su arma." << endl;
    }

    void recibirDano(int cantidad) {
        vida -= cantidad;
        if (vida < 0) vida = 0;
    }

    bool EstaVivo() const {
        return vida > 0;
    }

    void recuperarVida(int cantidad) {
        vida += cantidad;
        if (vida > 30) vida = 30;
    }

    // ELIMINA ESTA SECCIÓN COMPLETA:
    // vector<Companero> companerosDisponibles = { ... };

    // Convierte CrearCompanero en STATIC
    static Companero CrearCompanero(int indice) {
        switch (indice) {
        case 0:
            return Companero("Garen", 30, 1, Arma("Espada de Hierro", 5, 50));
        case 1:
            return Companero("Apolo", 20, 2, Arma("Arco de Madera", 4, 40));
        case 2:
            return Companero("Pucci", 15, 4, Arma("Libro de Hechizos", 6, 60));
        default:
            return Companero("Desconocido", 10, 1, Arma("Sin arma", 0, 0));
        }
    }
};
#endif // ALIADOS_H