#ifndef ARSENAL_H
#define ARSENAL_H



#include <vector>
#include <string>
#include "Armas.h"

using namespace std;

class Arsenal {
public:
    // Función que devuelve el arsenal según el nivel
    static vector<Arma> ObtenerArsenalPorNivel(int nivel) {
        switch (nivel) {
        case 1:
            return {
                Arma("Espada de Hierro", 5, 50),
                Arma("Hacha de Piedra", 6, 60),
                Arma("Lanza Básica", 4, 40),
                Arma("Libro de hechizos para principiantes", 7, 70)
            };
        case 2:
            return {
                Arma("Espada de Acero", 10, 100),
                Arma("Hacha de Hierro", 11, 110),
                Arma("Arco de Madera", 9, 90)
            };
        case 3:
            return {
                Arma("Espada Mágica", 15, 150),
                Arma("Hacha Legendaria", 16, 160),
                Arma("Arco de Fuego", 14, 140)
            };
        case 4:
            return {
                Arma("Espada de Diamante", 20, 200),
                Arma("Hacha de Obsidiana", 21, 210),
                Arma("Lanza de Rayo", 19, 190)
            };
        case 5:
            return {
                Arma("Excálibur", 25, 300),
                Arma("Mjolnir", 26, 320),
                Arma("Relámpago Divino", 24, 280)
            };
        default:
            return {
                Arma("Espada de Hierro", 5, 50),
                Arma("Hacha de Piedra", 6, 60),
                Arma("Lanza Básica", 4, 40)
            };
        };
    };
	// Función para obtener todo el arsenal
    static vector<Arma> ObtenerTodoElArsenal() {
        return {
            // Nivel 1
            Arma("Espada de Hierro", 5, 50),
            Arma("Hacha de Piedra", 6, 60),
            Arma("Lanza Básica", 4, 40),
            // Nivel 2
            Arma("Espada de Acero", 10, 100),
            Arma("Hacha de Hierro", 11, 110),
            Arma("Arco de Madera", 9, 90),
            // Nivel 3
            Arma("Espada Mágica", 15, 150),
            Arma("Hacha Legendaria", 16, 160),
            Arma("Arco de Fuego", 14, 140),
            // Nivel 4
            Arma("Espada de Diamante", 20, 200),
            Arma("Hacha de Obsidiana", 21, 210),
            Arma("Lanza de Rayo", 19, 190),
            // Nivel 5
            Arma("Excálibur", 25, 300),
            Arma("Mjolnir", 26, 320),
            Arma("Relámpago Divino", 24, 280)
        };
	}
};

#endif // ARSENAL_H