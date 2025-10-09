#include <iostream>
#include <cstdlib>  
#include <ctime>


using namespace std;

int Dado1 = 0;
int Dado2 = 0;
int suma = 0;

int TirarDados() {
    srand(time(0));
    Dado1 = rand() % 6 + 1; // Genera un número aleatorio entre 1 y 6
    Dado2 = rand() % 6 + 1; // Genera otro número aleatorio entre 1 y 6 

    suma = Dado1 + Dado2;
    return suma, Dado1, Dado2;
}


void MostrarDados() {
    cout << "Dado 1: " << Dado1 << endl;
    cout << "Dado 2: " << Dado2 << endl;
    cout << "Suma: " << suma << endl;
};
