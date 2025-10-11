#ifndef GUARDADOR_H
#define GUARDADOR_H

#include <fstream>
#include <sstream>
#include "Jugador.h"
#include "Mochila.h"
#include "Party.h"

using namespace std;

class Guardador {
public:
    struct DatosGuardados {
        int nivel;
        int posX, posY;
        int vidaJugador, vidaTotalJugador;
        int ataqueJugador;
        vector<Arma> armasInventario;
        vector<string> nombresAliados;
    };

    static bool Guardar(const string& archivo, int nivel, int posX, int posY,
        Jugador& jugador, Mochila& mochila, Party& party) {
        ofstream file(archivo);
        if (!file.is_open()) return false;

        // Guardar datos del jugador
        file << nivel << "\n";
        file << posX << " " << posY << "\n";
        file << jugador.vida << " " << jugador.vidaTotal << " " << jugador.ataque << "\n";

        // Guardar armas del inventario
        file << mochila.GetCantidadArmas() << "\n";
        for (int i = 0; i < mochila.GetCantidadArmas(); i++) {
            Arma arma = mochila.ObtenerArma(i);
            file << arma.nombre << "|" << arma.dano << "|" << arma.precio << "\n";
        }

        // Guardar aliados
        file << party.obtenerNumCompaneros() << "\n";
        for (int i = 0; i < party.obtenerNumCompaneros(); i++) {
            auto aliado = party.obtenerCompanero(i);
            file << aliado->getNombre() << "\n";
        }

        file.close();
        return true;
    }

    static bool Cargar(const string& archivo, DatosGuardados& datos) {
        ifstream file(archivo);
        if (!file.is_open()) return false;

        string linea;

        // Cargar nivel y posición
        getline(file, linea);
        datos.nivel = stoi(linea);

        getline(file, linea);
        stringstream ss(linea);
        ss >> datos.posX >> datos.posY;

        // Cargar datos del jugador
        getline(file, linea);
        stringstream ss2(linea);
        ss2 >> datos.vidaJugador >> datos.vidaTotalJugador >> datos.ataqueJugador;

        // Cargar armas
        getline(file, linea);
        int cantidadArmas = stoi(linea);
        for (int i = 0; i < cantidadArmas; i++) {
            getline(file, linea);
            size_t pos1 = linea.find('|');
            size_t pos2 = linea.find('|', pos1 + 1);

            string nombre = linea.substr(0, pos1);
            int dano = stoi(linea.substr(pos1 + 1, pos2 - pos1 - 1));
            int precio = stoi(linea.substr(pos2 + 1));

            datos.armasInventario.push_back(Arma(nombre, dano, precio));
        }

        // Cargar aliados
        getline(file, linea);
        int cantidadAliados = stoi(linea);
        for (int i = 0; i < cantidadAliados; i++) {
            getline(file, linea);
            datos.nombresAliados.push_back(linea);
        }

        file.close();
        return true;
    }

    static bool ExisteArchivo(const string& archivo) {
        ifstream file(archivo);
        return file.good();
    }
};

#endif // GUARDADOR_H