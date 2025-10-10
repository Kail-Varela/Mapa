
#include <iostream>
#include <cstdlib>  
#include <ctime>

using namespace std;

// Variables globales para dados (deben ser extern para poder usarlas en otros archivos)
extern int Dado1;
extern int Dado2;
extern int suma;

extern int Dado1C;
extern int Dado2C;
extern int sumaC;

extern int Dado1E;
extern int Dado2E;
extern int sumaE;


// Variables globales para dados
int Dado1 = 0;
int Dado2 = 0;
int suma = 0;

int Dado1C = 0;
int Dado2C = 0;
int sumaC = 0;

int Dado1E = 0;
int Dado2E = 0;
int sumaE = 0;

// Bandera para verificar si ya se inicializó la semilla
bool semillaInicializada = false;

// Función para inicializar la semilla una sola vez
void InicializarSemilla() {
    if (!semillaInicializada) {
        srand(time(0));
        semillaInicializada = true;
    }
}

void TirarDados() {
    InicializarSemilla();
    Dado1 = rand() % 6 + 1;
    Dado2 = rand() % 6 + 1;
    suma = Dado1 + Dado2;
}

void TirarDadosDeCombate() {
    InicializarSemilla();
    Dado1C = rand() % 6 + 1;
    Dado2C = rand() % 6 + 1;
    sumaC = Dado1C + Dado2C;
}

void TirarDadosEnemigo() {
    InicializarSemilla();
    Dado1E = rand() % 6 + 1;
    Dado2E = rand() % 6 + 1;
    sumaE = Dado1E + Dado2E;
}

void MostrarDados() {
    cout << "Dado 1: " << Dado1 << endl;
    cout << "Dado 2: " << Dado2 << endl;
    cout << "Suma: " << suma << endl;
}
