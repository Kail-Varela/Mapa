#pragma once

#include <string>
#include <vector>
#include <cstdlib>

using namespace std;

class Enemigo {
public:
    string nombre;
    int vidaMaxima;
    int vida;
    int ataque;
    // Constructor
    Enemigo(int p) {
        nombre = ObtenerNombreAleatorio();
        vidaMaxima = p + 1;
        vida = p + 1;
        ataque = p;
    }

    // Obtener nombre aleatorio de la lista
    string ObtenerNombreAleatorio() {
        vector<string> nombres = {
           "Juan", "María", "Carlos", "Ana", "Pedro",
            "Rosa", "Luis", "Carmen", "José", "Isabel",
            "Francisco", "Teresa", "Manuel", "Francisca", "Antonio",
            "Concepción", "Diego", "Dolores", "Javier", "Mercedes",
            "Fernando", "Pilar", "Enrique", "Marta", "Rodrigo",
            "Patricia", "Alejandro", "Laura", "Guillermo", "Silvia",
            "Ricardo", "Susana", "Ramón", "Beatriz", "Salvador",
            "Gloria", "Héctor", "Esperanza", "Andrés", "Aurelia",
            "Arturo", "Consuelo", "Ángel", "Soledad", "Pablo",
            "Virtudes", "Jaime", "Milagros", "Julio", "Amparo"
        };
        return nombres[rand() % nombres.size()];
    }

    // Función para atacar
    int Atacar() {
        return ataque;
    }

    // Función para recibir daño
    void RecibirDaño(int daño) {
        vida -= daño;
        if (vida < 0) {
            vida = 0;
        }
    }

    // Verificar si el enemigo está vivo
    bool EstaVivo() {
        return vida > 0;
    }

};

// ======================================================
// 🧿 Subclase Boss (Jefe Final)
// ======================================================
class Boss : public Enemigo {
public:
    Boss(int nivel) : Enemigo(nivel) {
        nombre = "Arcángel Lurovia";
        vidaMaxima = nivel * 3 + 20;
        vida = vidaMaxima;
        ataque = nivel * 2 + 10;
    }
};
