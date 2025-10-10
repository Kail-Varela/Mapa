#ifndef COFRE_H
#define COFRE_H

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>
#include <string>
#include "Mochila.h"
#include "Arsenal.h"
#include "Jugador.h"

using namespace std;

class Cofre {
private:
    vector<Arma> armas;
    Mochila* mochila;
    int nivelActual;
    Jugador* jugador;
public:
    // Constructor con jugador incluido
    Cofre(Mochila* m = nullptr, int nivel = 1, Jugador* j = nullptr)
        : mochila(m), jugador(j), nivelActual(nivel) {
        // Cargar armas del arsenal según el nivel
        armas = Arsenal::ObtenerArsenalPorNivel(nivel);
    }
    // Obtener tipo aleatorio (0: Arma, 1: Ps extra, 2: Cura)
    int ObtenerTipoCofre() {
        return rand() % 3;
    }
    // Obtener arma aleatoria de la lista
    Arma ObtenerArmaAleatoria() {
        if (armas.empty()) {
            return Arma("Sin arma", 0, 0);
        }
        return armas[rand() % armas.size()];
    }
    // Abrir cofre
    void AbrirCofre() {
        int tipo = ObtenerTipoCofre();
        if (tipo == 0) {  // Es un arma
            Arma armaObtenida = ObtenerArmaAleatoria();
            if (mochila) {
                mochila->AgregarArma(armaObtenida);
            }
            cout << "✓ Has encontrado: " << armaObtenida.nombre
                << " (Daño: " << armaObtenida.dano << ")" << endl;
        }
        else if (tipo == 1) {  // Ps extra
            if (jugador) {  // Verificar que el jugador no sea nullptr
                jugador->PsExtra();
                cout << "✓ Has encontrado Puntos de Salud extra!" << endl;
            }
        }
        else if (tipo == 2) {  // Cura
            if (jugador) {  // Verificar que el jugador no sea nullptr
                jugador->cura();
                cout << "✓ Has encontrado una pocion de cura!" << endl;
            }
        }
    }
    // Establecer la mochila
    void SetMochila(Mochila* m) {
        mochila = m;
    }
    // Establecer el jugador
    void SetJugador(Jugador* j) {
        jugador = j;
    }
};

#endif // COFRE_H