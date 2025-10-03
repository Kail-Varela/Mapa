using namespace std;
#include <iostream>
#include <vector>
#include <cstdlib>  
#include <ctime>

int tam = 10;


vector<vector<int>> CrearMatriz() {
    return vector<vector<int>>(tam, vector<int>(tam, 0));
}

void LlenarMatrizLP(vector<vector<int>>& matriz, int min = 0, int max = 3) {
    srand(time(0));

    int I = rand() % 10;
	int J = rand() % 10;


	//Generar Posicion Inicial
	matriz[9][0] = -1;

	//Generar Posicion Final
	matriz[0][9] = -2;


    //Generar Tavernas

    for (int i = 5; i != 0;) {
        if (matriz[I][J] == 0) {
            matriz[I][J] = 2;
            I = rand() % 10;
            J = rand() % 10;
            i--;
        }
        else {
            I = rand() % 10;
            J = rand() % 10;
        }

    }
    //generar cofres

   for (int i = 15; i != 0;) {
        if (matriz[I][J] == 0) {
            matriz[I][J] = 1;
            I = rand() % 10;
            J = rand() % 10;
            i--;
        }
        else {
            I = rand() % 10;
            J = rand() % 10;
        }

   }

    //Generar Posiciones de Enemigos

    for (int i = 10; i != 0;) {
        if (matriz[I][J] == 0) {
            matriz[I][J] = 4;
            I = rand() % 10;
            J = rand() % 10;
            i--;
        }
        else {
            I = rand() % 10;
            J = rand() % 10;
        }
    }
    // Generar puntos de guardado

    for (int i = 10; i != 0;) {
        if (matriz[I][J] == 0) {
            matriz[I][J] = 4;
            I = rand() % 10;
            J = rand() % 10;
            i--;
        }
        else {
            I = rand() % 10;
            J = rand() % 10;
        }
    }
    // Generar puntos de guardado

    for (int i = 3; i != 0;) {
        if (matriz[I][J] == 0) {
            matriz[I][J] = -3;
            I = rand() % 10;
            J = rand() % 10;
            i--;
        }
        else {
           I = rand() % 10;
           J = rand() % 10;
        }

    }
}


void imprimirMatriz(vector<vector<int>>& matriz) {
    for (int i = 0; i < tam; i++) {
        for (int j = 0; j < tam; j++) {
            cout << matriz[i][j] << " ";
        }
        cout << endl;
    }
}

void movimientojugador(vector<vector<int>>& matriz, int& x, int& y, char direccion) {
    matriz[x][y] = 0; // Limpiar la posición actual del jugador
    if (direccion == 'w' && x > 0) {
        x--; // Mover hacia arriba
    }
    else if (direccion == 's' && x < tam - 1) {
        x++; // Mover hacia abajo
    }
    else if (direccion == 'a' && y > 0) {
        y--; // Mover hacia la izquierda
    }
    else if (direccion == 'd' && y < tam - 1) {
        y++; // Mover hacia la derecha
    }
    matriz[x][y] = -1; // Actualizar la nueva posición del jugador
}