#ifndef JUGADOR_H
#define JUGADOR_H

using namespace std;


class Jugador {
public:
	bool muerte = false;
	int vidaTotal = 3;
	int vida;
	int ataque;


	Jugador() {
		vidaTotal = 3;
		vida = 3;
		ataque = 1;
	}

	void PsExtra() {
		vidaTotal += 1;
	}
	void cura() {
		if (vida != vidaTotal) {
			//recuperar 10% de vida total no menos de 1
			int cura = vidaTotal * 0.1;
			if (cura < 1) {
				cura = 1;
			}
			vida += cura;
			
		}
	}
	void recibirDaño(int daño) {
		vida -= daño;
		if (vida < 0) {
			bool muerte = true;
			vida = 0;

		}
	}
	int atacar(){
		return ataque;
	}
	void setterArma(int ataqueArma) {
		ataque=ataque + ataqueArma;
	}
	void imprimirEstado() {
		cout << "Vida: " << vida << "/" << vidaTotal << ", Ataque: " << ataque << endl;
	}
};

#endif // JUGADOR_H


