#include <SFML/Graphics.hpp>
#include "Matriz.h"

using namespace std;
using namespace sf;



int main(){
    vector<vector<int>> Nivel1;
    

    Nivel1 = CrearMatriz();

    LlenarMatrizLP(Nivel1);


    imprimirMatriz(Nivel1);

    sf::RenderWindow window(sf::VideoMode(600, 600), "SFML works!");
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);

    while (window.isOpen()) {

        Event movimento;
        Event event;
        while (window.pollEvent(event)) {

            if (event.type == Event::KeyPressed) {
                if (event.key.code == Keyboard::W) {
					movimientojugador(Nivel1, 9, 0, 'w');
                    cout << "Arriba" << endl;
				}
            }

            if (event.type == Event::Closed) {
                window.close();
            }


        }

        window.clear();
        window.draw(shape);
        window.display();
    }
        return 0;
}