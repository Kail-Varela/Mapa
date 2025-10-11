using namespace std;
#include <iostream>
#include <vector>
#include <cstdlib>  
#include <ctime>

int tam = 10;


vector<vector<int>> CrearMatriz() {
    return vector<vector<int>>(tam, vector<int>(tam, 0));
}

void MatrizPj(vector<vector<int>> & matriz) {
	matriz[0][0] = -1;
}





void LlenarMatrizL1(vector<vector<int>>& matriz) {
    srand(time(0));

    int I = rand() % 10;
	int J = rand() % 10;


	//Generar Posicion Inicial
	matriz[0][0] = -1;

	//Generar Posicion Final
	matriz[9][9] = -2;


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
	// Generar enemigos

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

void LlenarMatrizL2(vector<vector<int>>& matriz) {
    srand(time(0));
    int I = rand() % 10;
    int J = rand() % 10;
    //Generar Posicion Inicial
    matriz[0][0] = -1;
    //Generar Posicion Final
    matriz[9][9] = -2;
    //Generar Tavernas
    for (int i = 3; i != 0;) {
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
    for (int i = 10; i != 0;) {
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

void LlenarMatrizL3(vector<vector<int>>& matriz) {
    srand(time(0));
    int I = rand() % 10;
    int J = rand() % 10;
    //Generar Posicion Inicial
    matriz[0][0] = -1;
    //Generar Posicion Final
    matriz[9][9] = -2;
    //Generar Tavernas
    for (int i = 3; i != 0;) {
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
    for (int i = 10; i != 0;) {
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

void LlenarMatrizL4(vector<vector<int>>& matriz) {
    srand(time(0));
    int I = rand() % 10;
    int J = rand() % 10;
    //Generar Posicion Inicial
    matriz[0][0] = -1;
    //Generar Posicion Final
    matriz[9][9] = -2;
    //Generar Tavernas
    for (int i = 1; i != 0;) {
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
    for (int i = 5; i != 0;) {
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
    for (int i = 1; i != 0;) {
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

void LlenarMatrizL5(vector<vector<int>>& matriz) {
    srand(time(0));
    int I = rand() % 10;
    int J = rand() % 10;
    //Generar Posicion Inicial
    matriz[0][0] = -1;
    //Generar Posicion Final
    matriz[9][9] = -4;
    //Generar Tavernas
    for (int i = 3; i != 0;) {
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
    for (int i = 10; i != 0;) {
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
    cout << "========================================" << endl;
}

void movimientojugador(vector<vector<int>>& matriz, int& x, int& y, char direccion) {
    // Calcular nueva posición según la dirección
    int nuevaX = x;
    int nuevaY = y;

    if (direccion == 'w') {
        nuevaX--;
    }
    else if (direccion == 's') {
        nuevaX++;
    }
    else if (direccion == 'a') {
        nuevaY--;
    }
    else if (direccion == 'd') {
        nuevaY++;
    }

    // Verificar si la nueva posición está dentro de los límites
    if (nuevaX >= 0 && nuevaX < tam && nuevaY >= 0 && nuevaY < tam) {
        matriz[x][y] = 0; // Limpiar la posición actual
        x = nuevaX;       // Actualizar posición
        y = nuevaY;
        matriz[x][y] = -1; // Colocar jugador en nueva posición
    }
    // Si está fuera de límites, no hace nada (el jugador no se mueve)
}


int validacionOb(vector<vector<int>>& matriz, int& x, int& y) {
    // Verificar límites primero
    if (x < 0 || x >= tam || y < 0 || y >= tam) {
        return 0; // Fuera de límites
    }
    else if (matriz[x][y] == 4) {
        cout << "¡Encuentras un enemigo! Prepárate para la batalla." << endl;
        return 1;
    }
    else if (matriz[x][y]== -2){
        cout << "¡Has llegado al final del nivel!" << endl;
		return 2;
    }
    else if (matriz[x][y] == -4) {
        return 3;
	}
    
}

int validacionNo(vector<vector<int>>& matriz, int& x, int& y) {
    // Verificar límites primero
    if (x < 0 || x >= tam || y < 0 || y >= tam) {
        return 0; // Fuera de límites
    }
    else if (matriz[x][y] == 1) {
        cout << "Has encontrado un cofre!" << endl;
        return 1;
    }
    else if (matriz[x][y] == 2) {
        cout << "Has entrado en una taberna!" << endl;
        return 2;
    }
    else if (matriz[x][y] == -2) {
        cout << "Has llegado al final del nivel!" << endl;
        return 3;
    }
    else if (matriz[x][y] == -3) {
        cout << "Has guardado tu progreso!" << endl;
        return 4;
    }
}

void Rvision(vector<vector<int>>& matriz) {
   matriz[0][0] = -1;
   matriz[1][0] = 1;
   matriz[1][1] = 1;
   matriz[0][1] = 1;
}

void MoverVision(vector<vector<int>>& matriz, int x, int y, char direccion) {
    // Primero, ocultar todo el mapa (poner todo en 0)
    for (int i = 0; i < tam; i++) {
        for (int j = 0; j < tam; j++) {
            matriz[i][j] = 0;
        }
    }

    // Luego, desbloquear solo los 8 espacios alrededor + la posición actual (3x3)
    for (int i = -1; i <= 1; i++) {
        for (int j = -1; j <= 1; j++) {
            int newX = x + i;
            int newY = y + j;

            // Verificar que esté dentro de los límites de la matriz
            if (newX >= 0 && newX < tam && newY >= 0 && newY < tam) {
                matriz[newX][newY] = 1;
            }
        }
    }
}
