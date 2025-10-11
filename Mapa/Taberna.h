#ifndef TABERNA_H
#define TABERNA_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Party.h"
#include "Aliados.h"
#include "Botones.h"

using namespace sf;
using namespace std;

class Taberna {
private:
    vector<shared_ptr<Companero>> mercenarios;
    Party* party;
    Font* fuente;
    bool visible;

    // Interfaz gráfica
    RectangleShape fondo;
    Text textoTitulo;
    Text textoMensaje;
    vector<RectangleShape> botonesMercenarios;
    vector<Text> textosMercenarios;
    vector<Text> textosVida;

public:
    Taberna(Party* p, Font* f) : party(p), fuente(f), visible(false) {
        // Crear mercenarios disponibles
        mercenarios.push_back(make_shared<Companero>("Garen", 30, 1, Arma("Espada de Hierro", 5, 50)));
        mercenarios.push_back(make_shared<Companero>("Apolo", 20, 2, Arma("Arco de Madera", 4, 40)));
        mercenarios.push_back(make_shared<Companero>("Pucci", 15, 4, Arma("Libro de Hechizos", 6, 60)));

        // Configurar fondo
        fondo.setSize(Vector2f(700.f, 500.f));
        fondo.setFillColor(Color(139, 69, 19, 240)); // Color marrón taberna
        fondo.setOutlineThickness(3);
        fondo.setOutlineColor(Color::White);

        if (fuente) {
            textoTitulo.setFont(*fuente);
            textoTitulo.setString("TABERNA - RECLUTAR ALIADOS");
            textoTitulo.setCharacterSize(32);
            textoTitulo.setFillColor(Color::Yellow);

            textoMensaje.setFont(*fuente);
            textoMensaje.setCharacterSize(18);
            textoMensaje.setFillColor(Color::White);
        }
    }

    void Mostrar() {
        visible = true;
        ActualizarInterfaz();
    }

    void Ocultar() { visible = false; }
    bool EsVisible() const { return visible; }

    void ActualizarInterfaz() {
        if (!fuente) return;

        float x = fondo.getPosition().x;
        float y = fondo.getPosition().y;

        // Posicionar título
        FloatRect bounds = textoTitulo.getLocalBounds();
        textoTitulo.setPosition(x + (700 - bounds.width) / 2, y + 20);

        // Limpiar botones
        botonesMercenarios.clear();
        textosMercenarios.clear();
        textosVida.clear();

        int mercenarioReclutado = 0;
        for (int i = 0; i < party->obtenerNumCompaneros(); i++) {
            auto aliado = party->obtenerCompanero(i);
            for (const auto& merc : mercenarios) {
                if (merc->getNombre() == aliado->getNombre()) {
                    mercenarioReclutado++;
                    break;
                }
            }
        }

        // Crear botones para mercenarios disponibles
        for (int i = 0; i < mercenarios.size(); i++) {
            // Verificar si ya está reclutado
            bool yaReclutado = false;
            for (int j = 0; j < party->obtenerNumCompaneros(); j++) {
                if (party->obtenerCompanero(j)->getNombre() == mercenarios[i]->getNombre()) {
                    yaReclutado = true;
                    break;
                }
            }

            if (!yaReclutado && party->hayEspacio()) {
                RectangleShape boton;
                boton.setSize(Vector2f(600.f, 60.f));
                boton.setFillColor(Color(200, 100, 50));
                boton.setOutlineThickness(2);
                boton.setOutlineColor(Color::White);
                boton.setPosition(x + 50, y + 100 + i * 80);
                botonesMercenarios.push_back(boton);

                Text textoNombre;
                textoNombre.setFont(*fuente);
                textoNombre.setString(mercenarios[i]->getNombre() + " - Vida: " +
                    to_string(mercenarios[i]->getVida()) + " Dmg: " +
                    to_string(mercenarios[i]->getDano()));
                textoNombre.setCharacterSize(16);
                textoNombre.setFillColor(Color::White);
                textoNombre.setPosition(x + 60, y + 110 + i * 80);
                textosMercenarios.push_back(textoNombre);
            }
        }

        if (party->hayEspacio()) {
            textoMensaje.setString("Haz clic para reclutar a un aliado");
        }
        else {
            textoMensaje.setString("Tu party esta llena");
        }
        textoMensaje.setPosition(x + 50, y + 450);
    }

    void ManejarEvento(const Event& event, const RenderWindow& window) {
        if (!visible) return;

        if (event.type == Event::MouseButtonPressed && event.mouseButton.button == Mouse::Left) {
            Vector2f mousePos = window.mapPixelToCoords(
                Vector2i(event.mouseButton.x, event.mouseButton.y));

            for (int i = 0; i < botonesMercenarios.size(); i++) {
                if (botonesMercenarios[i].getGlobalBounds().contains(mousePos)) {
                    // Encontrar cual mercenario se clickeó
                    int conteo = 0;
                    for (int j = 0; j < mercenarios.size(); j++) {
                        bool yaReclutado = false;
                        for (int k = 0; k < party->obtenerNumCompaneros(); k++) {
                            if (party->obtenerCompanero(k)->getNombre() == mercenarios[j]->getNombre()) {
                                yaReclutado = true;
                                break;
                            }
                        }
                        if (!yaReclutado) {
                            if (conteo == i) {
                                party->reclutarCompanero(mercenarios[j]);
                                ActualizarInterfaz();
                                return;
                            }
                            conteo++;
                        }
                    }
                }
            }
        }
    }

    void Dibujar(RenderWindow& window) {
        if (!visible) return;

        window.draw(fondo);
        window.draw(textoTitulo);

        for (const auto& boton : botonesMercenarios) {
            window.draw(boton);
        }

        for (const auto& texto : textosMercenarios) {
            window.draw(texto);
        }

        window.draw(textoMensaje);
    }

    void SetPosicion(float x, float y) {
        fondo.setPosition(x, y);
        ActualizarInterfaz();
    }

    void CentrarEnPantalla(float anchoVentana, float altoVentana) {
        float x = (anchoVentana - 700) / 2;
        float y = (altoVentana - 500) / 2;
        SetPosicion(x, y);
    }
};

#endif // TABERNA_H
