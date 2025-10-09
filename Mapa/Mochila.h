#ifndef MOCHILA_H
#define MOCHILA_H

#include <vector>
#include <string>
#include <iostream>

using namespace std;

class Mochila {
private:
    vector<string> armas;
    int capacidadMaxima;

public:
    Mochila(int capacidad = 10)
        : capacidadMaxima(capacidad) {
    }

    // Agregar arma a la mochila
    void AgregarArma(const string& arma) {
        if (armas.size() < capacidadMaxima) {
            armas.push_back(arma);
            cout << "✓ " << arma << " agregada a la mochila!" << endl;
        }
        else {
            cout << "✗ ¡La mochila está llena! No puedes cargar más armas." << endl;
        }
    }

    // Remover arma de la mochila
    void RemoverArma(int indice) {
        if (indice >= 0 && indice < armas.size()) {
            cout << "✓ " << armas[indice] << " removida de la mochila." << endl;
            armas.erase(armas.begin() + indice);
        }
        else {
            cout << "✗ Índice inválido." << endl;
        }
    }

    // Obtener arma por índice
    string ObtenerArma(int indice) const {
        if (indice >= 0 && indice < armas.size()) {
            return armas[indice];
        }
        return "Sin arma";
    }

    // Mostrar todas las armas en la mochila
    void MostrarArmas() const {
        cout << "\n--- MOCHILA ---" << endl;
        if (armas.empty()) {
            cout << "La mochila está vacía." << endl;
        }
        else {
            for (int i = 0; i < armas.size(); i++) {
                cout << i + 1 << ". " << armas[i] << endl;
            }
        }
        cout << "Espacio: " << armas.size() << "/" << capacidadMaxima << endl;
        cout << "---------------\n" << endl;
    }

    // Obtener cantidad de armas
    int GetCantidadArmas() const {
        return armas.size();
    }

    // Verificar si la mochila está llena
    bool EstaLlena() const {
        return armas.size() >= capacidadMaxima;
    }

    // Vaciar la mochila
    void VaciarMochila() {
        armas.clear();
        cout << "La mochila ha sido vaciada." << endl;
    }
};

#endif // MOCHILA_H