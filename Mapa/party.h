#ifndef PARTY_H
#define PARTY_H

#include <vector>
#include <memory>
#include "Aliados.h"

using namespace std;

class Mochila;

class Party {
private:
    vector<shared_ptr<Companero>> companeros;
    Mochila* inventarioGlobal;
    static const int MAX_COMPANEROS = 3;

public:
	// Constructor
    
    Party(Mochila* inventario) : inventarioGlobal(inventario) {}

    // Reclutar un nuevo compañero
    void reclutarCompanero(shared_ptr<Companero> nuevo) {
        if (companeros.size() >= MAX_COMPANEROS) {
            return;
        }
        companeros.push_back(nuevo);
    }
    void setInventario(Mochila* inventario) {
        inventarioGlobal = inventario;
    }
    // Obtener un compañero por índice
    shared_ptr<Companero> obtenerCompanero(int indice) {
        if (indice >= 0 && indice < companeros.size()) {
            return companeros[indice];
        }
        return nullptr;
    }

    // Obtener número de compañeros actuales
    int obtenerNumCompaneros() const {
        return companeros.size();
    }

    // Verificar si hay espacio para más compañeros
    bool hayEspacio() const {
        return companeros.size() < MAX_COMPANEROS;
    }

    // Obtener vector de compañeros
    vector<shared_ptr<Companero>>& obtenerCompaneros() {
        return companeros;
    }

    // Obtener referencia al inventario
    Mochila* obtenerInventario() const {
        return inventarioGlobal;
    }
	// Agregar compañero directamente (para pruebas)
    void agregarCompaneroParaPruebas() {
        companeros.push_back(make_shared<Companero>("Garen", 30, 1, Arma("Espada de Hierro", 5, 50)));
        companeros.push_back(make_shared<Companero>("Apolo", 20, 2, Arma("Arco de Madera", 4, 40)));
        companeros.push_back(make_shared<Companero>("Pucci", 15, 4, Arma("Libro de Hechizos", 6, 60)));
	}

    

    // Destructor
    ~Party() = default;
};

#endif // PARTY_H