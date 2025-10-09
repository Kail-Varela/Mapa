#include <string>
using namespace std;


class Enemigo {
public:
	string nombre;
	int vidaMaxima;
	int vida;
	int ataque;
private:
	Enemigo(int p) {
		nombre = "Goblin";
		vidaMaxima = p + 1;
		vida = p + 1;
		ataque = p;
	}
	int atacar() {
		return ataque;
	}
	void recibirDaño(int daño) {
		vida -= daño;
		if (vida < 0) {
			vida = 0;
		}
	}
};

