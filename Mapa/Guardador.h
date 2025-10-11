#ifndef GUARDADOR_H
#define GUARDADOR_H

#include <fstream>
#include <sstream>
#include "Jugador.h"
#include "Mochila.h"
#include "Party.h"
#include "Armas.h"

using namespace std;

class Guardador {
public:
    struct DatosGuardados {
        int nivel;
        int posX, posY;
        int vidaJugador, vidaTotalJugador, ataqueJugador;
        vector<Arma> armasInventario;
        vector<pair<string, Arma>> aliados; // nombre + arma equipada
    };

    // ✅ Guardar datos completos
    static bool Guardar(const string& archivo, int nivel, int posX, int posY,
        Jugador& jugador, Mochila& mochila, Party& party) {

        ofstream file(archivo);
        if (!file.is_open()) return false;

        // Datos del jugador
        file << nivel << "\n";
        file << posX << " " << posY << "\n";
        file << jugador.vida << " " << jugador.vidaTotal << " " << jugador.ataque << "\n";

        // Guardar inventario
        file << mochila.GetCantidadArmas() << "\n";
        for (int i = 0; i < mochila.GetCantidadArmas(); i++) {
            Arma arma = mochila.ObtenerArma(i);
            file << arma.nombre << "|" << arma.dano << "|" << arma.precio << "\n";
        }

        // Guardar aliados
        file << party.obtenerNumCompaneros() << "\n";
        for (int i = 0; i < party.obtenerNumCompaneros(); i++) {
            auto aliado = party.obtenerCompanero(i);
            Arma armaAliado = aliado->getArma();
            file << aliado->getNombre() << "|" << armaAliado.nombre
                 << "|" << armaAliado.dano << "|" << armaAliado.precio << "\n";
        }

        file.close();
        return true;
    }

    // ✅ Cargar datos completos
    static bool Cargar(const string& archivo, DatosGuardados& datos) {
        ifstream file(archivo);
        if (!file.is_open()) return false;

        string linea;

        getline(file, linea);
        datos.nivel = stoi(linea);

        getline(file, linea);
        stringstream ss(linea);
        ss >> datos.posX >> datos.posY;

        getline(file, linea);
        stringstream ss2(linea);
        ss2 >> datos.vidaJugador >> datos.vidaTotalJugador >> datos.ataqueJugador;

        // Inventario
        getline(file, linea);
        int cantidadArmas = stoi(linea);
        for (int i = 0; i < cantidadArmas; i++) {
            getline(file, linea);
            size_t p1 = linea.find('|');
            size_t p2 = linea.find('|', p1 + 1);
            string nombre = linea.substr(0, p1);
            int dano = stoi(linea.substr(p1 + 1, p2 - p1 - 1));
            int precio = stoi(linea.substr(p2 + 1));
            datos.armasInventario.push_back(Arma(nombre, dano, precio));
        }

        // Aliados
        getline(file, linea);
        int cantidadAliados = stoi(linea);
        for (int i = 0; i < cantidadAliados; i++) {
            getline(file, linea);
            stringstream ssAliado(linea);
            string nombre, nombreArma;
            int dano, precio;
            getline(ssAliado, nombre, '|');
            getline(ssAliado, nombreArma, '|');
            ssAliado >> dano >> precio;
            datos.aliados.push_back({ nombre, Arma(nombreArma, dano, precio) });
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