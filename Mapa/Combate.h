#pragma once
#include <iostream>
#include <string>
#include <SFML/Graphics.hpp>
#include "Jugador.h"
#include "Enemigo.h"
#include "Dados.h"
#include "Botones.h"

using namespace std;
using namespace sf;

// Estados del combate
enum EstadoCombate {
    INICIO,
    TIRANDO_DADOS,
    MOSTRANDO_RESULTADO,
    FIN_VICTORIA,
    FIN_DERROTA
};

// Clase para manejar el combate gráfico
class SistemaCombate {
public:
    Jugador* jugador;
    Enemigo* enemigo;
    EstadoCombate estado;
    Font* fuente;

    // Textos
    Text textoVidaJugador;
    Text textoVidaEnemigo;
    Text textoMensaje;
    Text textoNombreEnemigo;
    Text textoDadosJugador;
    Text textoDadosEnemigo;

    // Dados visuales
    Sprite* dadoJugador1;
    Sprite* dadoJugador2;
    Sprite* dadoEnemigo1;
    Sprite* dadoEnemigo2;
    Texture* texturasDadosR;
    Texture* texturasDadosB;

    // Texturas de enemigos
    Texture* texturasEnemigos;
    Sprite spriteEnemigo;

    // Botón para tirar dados
    BotonCallBack* botonTirarDados;

    bool dadosTirados;
    Clock relojMensaje;
    float tiempoMostrarResultado;

    SistemaCombate(Jugador* j, Enemigo* e, Font* f, Texture* dadosR, Texture* dadosB, Texture* enemigos = nullptr)
        : jugador(j), enemigo(e), fuente(f), texturasDadosR(dadosR), texturasDadosB(dadosB), texturasEnemigos(enemigos) {
        estado = INICIO;
        dadosTirados = false;
        tiempoMostrarResultado = 4.0f;

        textoVidaEnemigo.setFont(*fuente);
        textoVidaEnemigo.setCharacterSize(30);
        textoVidaEnemigo.setFillColor(Color::Red);
        textoVidaEnemigo.setPosition(1100.f, 200.f);

        textoNombreEnemigo.setFont(*fuente);
        textoNombreEnemigo.setCharacterSize(35);
        textoNombreEnemigo.setFillColor(Color::White);
        textoNombreEnemigo.setPosition(1050.f, 150.f);
        textoNombreEnemigo.setString(enemigo->nombre);

        textoMensaje.setFont(*fuente);
        textoMensaje.setCharacterSize(28);
        textoMensaje.setFillColor(Color::Black);
        textoMensaje.setPosition(360.f, 750.f);
        textoMensaje.setString("Presiona el botón para tirar dados");

        textoDadosJugador.setFont(*fuente);
        textoDadosJugador.setCharacterSize(25);
        textoDadosJugador.setFillColor(Color::White);
        textoDadosJugador.setPosition(1350.f, 650.f);

        textoDadosEnemigo.setFont(*fuente);
        textoDadosEnemigo.setCharacterSize(25);
        textoDadosEnemigo.setFillColor(Color::Red);
        textoDadosEnemigo.setPosition(1320.f, 350.f);

        // Inicializar sprites de dados
        dadoJugador1 = new Sprite();
        dadoJugador2 = new Sprite();
        dadoEnemigo1 = new Sprite();
        dadoEnemigo2 = new Sprite();

        dadoJugador1->setScale(0.5f, 0.5f);
        dadoJugador2->setScale(0.5f, 0.5f);
        dadoEnemigo1->setScale(0.5f, 0.5f);
        dadoEnemigo2->setScale(0.5f, 0.5f);

        dadoJugador1->setPosition(1330.f, 700.f);
        dadoJugador2->setPosition(1430.f, 700.f);
        dadoEnemigo1->setPosition(1330.f, 400.f);
        dadoEnemigo2->setPosition(1430.f, 400.f);

        // Crear botón para tirar datos 
        botonTirarDados = new BotonCallBack(
            1330.f, 450.f, 200, 50,
            "TIRAR DADOS", *fuente, 24,
            [this]() {
                if (this->estado == INICIO) {
                    this->TirarDados();
                }
            }
        );

        // Configurar sprite del enemigo si hay texturas
        if (texturasEnemigos != nullptr) {
            // Detectar tipo de enemigo por nombre
            int indiceEnemigo = 0;
            if (enemigo->nombre.find("Goblin") != string::npos) indiceEnemigo = 0;
            else if (enemigo->nombre.find("Orco") != string::npos) indiceEnemigo = 1;
            else if (enemigo->nombre.find("Troll") != string::npos) indiceEnemigo = 2;
            else if (enemigo->nombre.find("Dragon") != string::npos) indiceEnemigo = 3;

            spriteEnemigo.setTexture(texturasEnemigos[indiceEnemigo]);
            spriteEnemigo.setScale(2.0f, 2.0f);
            spriteEnemigo.setPosition(1050.f, 250.f);
        }
    }

    ~SistemaCombate() {
        delete dadoJugador1;
        delete dadoJugador2;
        delete dadoEnemigo1;
        delete dadoEnemigo2;
        delete botonTirarDados;
    }

    void ActualizarTextos() {
        textoVidaJugador.setString("Tu Vida: " + to_string(jugador->vida));
        textoVidaEnemigo.setString("Vida: " + to_string(enemigo->vida));
    }

    void TirarDados() {
        if (!dadosTirados && estado == INICIO) {
            estado = TIRANDO_DADOS;
            textoMensaje.setString("Tirando dados...");

            // Tirar los dados usando las funciones globales
            TirarDadosDeCombate();  // Esto actualiza Dado1C, Dado2C, sumaC
            TirarDadosEnemigo();    // Esto actualiza Dado1E, Dado2E, sumaE

            // Actualizar texturas de dados con las variables globales
            dadoJugador1->setTexture(texturasDadosR[Dado1C - 1]);
            dadoJugador2->setTexture(texturasDadosR[Dado2C - 1]);
            dadoEnemigo1->setTexture(texturasDadosB[Dado1E - 1]);
            dadoEnemigo2->setTexture(texturasDadosB[Dado2E - 1]);

            // Actualizar textos con los resultados
            textoDadosJugador.setString("Tus dados: " + to_string(sumaC));
            textoDadosEnemigo.setString("Dados enemigo: " + to_string(sumaE));

            ResolverCombate();
            dadosTirados = true;
            estado = MOSTRANDO_RESULTADO;
            relojMensaje.restart();
        }
    }

    void ResolverCombate() {
        string mensaje = "";

        // Usar las variables globales sumaC y sumaE
        if (sumaC >= sumaE) {
            int dano = jugador->ataque;
            enemigo->vida -= dano;
            mensaje = "Atacas primero! Causas " + to_string(dano) + " de dano";

            if (enemigo->vida > 0) {
                int danoEnemigo =  enemigo->ataque;
                jugador->vida -= danoEnemigo;
                mensaje += "\n" + enemigo->nombre + " contraataca con " + to_string(danoEnemigo) + " de dano";
            }
        }
        else {
            int danoEnemigo = enemigo->ataque;
            jugador->vida -= danoEnemigo;
            mensaje = enemigo->nombre + " ataca primero! Causa " + to_string(danoEnemigo) + " de dano";

            if (jugador->vida > 0) {
                int dano = jugador->ataque;
                enemigo->vida -= dano;
                mensaje += "\nContraatacas con " + to_string(dano) + " de dano";
            }
        }

        textoMensaje.setString(mensaje);
        ActualizarTextos();

        // Verificar fin de combate
        if (enemigo->vida <= 0) {
            estado = FIN_VICTORIA;
            textoMensaje.setString("VICTORIA!\nHas derrotado a " + enemigo->nombre + "!\nPresiona ESPACIO para continuar");
            textoMensaje.setFillColor(Color::Black);
        }
        else if (jugador->vida <= 0) {
            estado = FIN_DERROTA;
            textoMensaje.setString("DERROTA!\n" + enemigo->nombre + " te ha derrotado...\nPresiona ESPACIO para continuar");
            textoMensaje.setFillColor(Color::Black);
        }
    }

    void Actualizar() {
        if (estado == MOSTRANDO_RESULTADO) {
            if (relojMensaje.getElapsedTime().asSeconds() >= tiempoMostrarResultado) {
                if (estado != FIN_VICTORIA && estado != FIN_DERROTA) {
                    estado = INICIO;
                    dadosTirados = false;
                    textoMensaje.setString("Presiona el botón para tirar dados");
                    textoMensaje.setFillColor(Color::Black);
                }
            }
        }
    }

    void ManejarEvento(Event& event, RenderWindow& window) {
        // Manejar evento del botón de tirar dados
        if (estado == INICIO) {
            botonTirarDados->handleEvent(event, window);
        }

        // Manejar evento de teclado para continuar
        if (event.type == Event::KeyPressed) {
            if (event.key.code == Keyboard::Space) {
                if (estado == FIN_VICTORIA || estado == FIN_DERROTA) {
                    // El combate termina con ESPACIO
                }
            }
        }
    }

    void Dibujar(RenderWindow& window) {
        ActualizarTextos();

        // Dibujar sprite del enemigo
        if (texturasEnemigos != nullptr) {
            window.draw(spriteEnemigo);
        }

        window.draw(textoVidaJugador);
        window.draw(textoVidaEnemigo);
        window.draw(textoNombreEnemigo);
        window.draw(textoMensaje);

        // Dibujar dados si ya fueron tirados
        if (dadosTirados) {
            window.draw(*dadoJugador1);
            window.draw(*dadoJugador2);
            window.draw(*dadoEnemigo1);
            window.draw(*dadoEnemigo2);
            window.draw(textoDadosJugador);
            window.draw(textoDadosEnemigo);
        }

        // Dibujar botón solo en estado INICIO
        if (estado == INICIO) {
            botonTirarDados->draw(window);
        }
    }

    bool CombateTerminado() {
        return (estado == FIN_VICTORIA || estado == FIN_DERROTA);
    }
};

// Función compatible con el código anterior (wrapper)
void IniciarBatalla(Jugador& jugador, Enemigo& enemigo) {
    cout << "ˇUn enemigo aparece! Es " << enemigo.nombre
        << " con " << enemigo.vida << " de vida y "
        << enemigo.ataque << " de ataque." << endl;
}