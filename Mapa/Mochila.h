#ifndef MOCHILA_H
#define MOCHILA_H

#include "Armas.h"
#include <vector>
#include <string>
#include <iostream>
#include <SFML/Graphics.hpp>
#include "Jugador.h"
#include "Party.h"

using namespace std;
using namespace sf;

class Mochila {
private:

    Jugador& jugador;
    Party* party;

    vector<Arma> armas;
    int capacidadMaxima;

    // Elementos gráficos
    RectangleShape fondo;
    Text textoMochila;
    Text textoCapacidad;
    vector<Text> textosArmas;
    vector<RectangleShape> botonesEliminar;
    vector<RectangleShape> botonesEquipar;
    vector<Text> textosBotones;
    Font* fuente;

    // Constantes de diseño
    float anchoVentana;
    float altoVentana;
    bool visible;
    int armaSeleccionada;
    bool mostradorAliados;

public:

    Mochila(Jugador& jugadorRef, Party* partyRef = nullptr, int capacidad = 10, Font* font = nullptr)
        : jugador(jugadorRef), party(partyRef), capacidadMaxima(capacidad), fuente(font),
        visible(false), armaSeleccionada(-1), mostradorAliados(false) {

        anchoVentana = 600.f;
        altoVentana = 500.f;

        // Fondo
        fondo.setSize(Vector2f(anchoVentana, altoVentana));
        fondo.setFillColor(Color(30, 30, 60, 230));
        fondo.setOutlineThickness(3);
        fondo.setOutlineColor(Color::White);

        if (fuente) {
            // Título
            textoMochila.setFont(*fuente);
            textoMochila.setString("MOCHILA");
            textoMochila.setCharacterSize(36);
            textoMochila.setFillColor(Color::Yellow);

            // Texto de capacidad
            textoCapacidad.setFont(*fuente);
            textoCapacidad.setCharacterSize(20);
            textoCapacidad.setFillColor(Color::White);
        }

        ActualizarInterfaz();
    }

    // Establecer posición de la ventana
    void SetPosicion(float x, float y) {
        fondo.setPosition(x, y);
        ActualizarInterfaz();
    }

    // Centrar en la pantalla
    void CentrarEnPantalla(float anchoPantalla, float altoPantalla) {
        float x = (anchoPantalla - anchoVentana) / 2;
        float y = (altoPantalla - altoVentana) / 2;
        SetPosicion(x, y);
    }

    // Mostrar/ocultar la mochila
    void Mostrar() { visible = true; }
    void Ocultar() { visible = false; }
    bool EsVisible() const { return visible; }

    // Agregar arma a la mochila
    void AgregarArma(const Arma& arma) {
        if (armas.size() < capacidadMaxima) {
            armas.push_back(arma);
            ActualizarInterfaz();
        }
    }

    // Remover UNA arma específica por índice (CORREGIDO)
    void RemoverArma(int indice) {
        if (indice >= 0 && indice < armas.size()) {
            armas.erase(armas.begin() + indice);
            ActualizarInterfaz();
        }
    }

    // Obtener arma por índice
    Arma ObtenerArma(int indice) const {
        if (indice >= 0 && indice < armas.size()) {
            return armas[indice];
        }
        return Arma("Sin arma", 0, 0);
    }

    // Obtener cantidad de armas
    int GetCantidadArmas() const {
        return armas.size();
    }
    const vector<Arma>& ObtenerArmas() const {
        return armas;
    }

    // Verificar si la mochila está llena
    bool EstaLlena() const {
        return armas.size() >= capacidadMaxima;
    }

    // Vaciar la mochila
    void VaciarMochila() {
        armas.clear();
        ActualizarInterfaz();
    }

    // Equipa arma al jugador
    void equiparArmaJugador(int indiceArma) {
        if (indiceArma < 0 || indiceArma >= armas.size()) return;

        Arma arma = armas[indiceArma];
        jugador.setterArma(arma.dano);
        RemoverArma(indiceArma);
        mostradorAliados = false;
        armaSeleccionada = -1;
    }

    // Equipa arma a un aliado específico
    void equiparArmaAliado(int indiceArma, int indiceAliado) {
        if (!party) return;
        if (indiceArma < 0 || indiceArma >= armas.size()) return;

        auto aliado = party->obtenerCompanero(indiceAliado);
        if (!aliado) return;

        // Equipar arma al aliado
        aliado->equiparArma(armas[indiceArma]);

        // Remover SOLO esa arma del inventario
        RemoverArma(indiceArma);

        mostradorAliados = false;
        armaSeleccionada = -1;
    }

    // Mostrar selector de aliados
    void mostrarSelectorAliados() {
        if (party && party->obtenerNumCompaneros() > 0) {
            mostradorAliados = true;
        }
    }

    // Mostrar selector de destino (jugador o aliados)
    void mostrarSelectorDestino() {
        mostradorAliados = true;
    }

    // Manejar eventos del mouse
    void ManejarEvento(const Event& event, const RenderWindow& window) {
        if (!visible) return;

        if (event.type == Event::MouseButtonPressed) {
            if (event.mouseButton.button == Mouse::Left) {
                Vector2f mousePos = window.mapPixelToCoords(
                    Vector2i(event.mouseButton.x, event.mouseButton.y));

                // Si está mostrando selector de aliados
                if (mostradorAliados && party) {
                    float x = fondo.getPosition().x;
                    float y = fondo.getPosition().y;

                    // Botón para equipar al jugador
                    RectangleShape botonJugador;
                    botonJugador.setSize(Vector2f(150, 30));
                    botonJugador.setPosition(x + 50, y + 150);

                    if (botonJugador.getGlobalBounds().contains(mousePos)) {
                        equiparArmaJugador(armaSeleccionada);
                        return;
                    }

                    // Botones para equipar a aliados
                    for (int i = 0; i < party->obtenerNumCompaneros(); i++) {
                        RectangleShape botoAliadoRect;
                        botoAliadoRect.setSize(Vector2f(150, 30));
                        botoAliadoRect.setPosition(x + 50, y + 190 + i * 40);

                        if (botoAliadoRect.getGlobalBounds().contains(mousePos)) {
                            equiparArmaAliado(armaSeleccionada, i);
                            return;
                        }
                    }
                }
                else {
                    // Verificar clic en botones de equipar
                    for (int i = 0; i < botonesEquipar.size(); i++) {
                        if (botonesEquipar[i].getGlobalBounds().contains(mousePos)) {
                            armaSeleccionada = i;
                            mostrarSelectorDestino();
                            break;
                        }
                    }

                    // Verificar clic en botones de eliminar (CORREGIDO: solo elimina ese arma)
                    for (int i = 0; i < botonesEliminar.size(); i++) {
                        if (botonesEliminar[i].getGlobalBounds().contains(mousePos)) {
                            RemoverArma(i);
                            break;
                        }
                    }
                }
            }
        }
    }

    // Actualizar la interfaz gráfica
    void ActualizarInterfaz() {
        if (!fuente) return;

        float x = fondo.getPosition().x;
        float y = fondo.getPosition().y;

        // Posicionar título
        FloatRect tituloBounds = textoMochila.getLocalBounds();
        textoMochila.setPosition(x + (anchoVentana - tituloBounds.width) / 2, y + 20);

        // Actualizar texto de capacidad
        textoCapacidad.setString("Espacio: " + to_string(armas.size()) + "/" + to_string(capacidadMaxima));
        textoCapacidad.setPosition(x + 20, y + 80);

        // Limpiar elementos anteriores
        textosArmas.clear();
        botonesEliminar.clear();
        botonesEquipar.clear();
        textosBotones.clear();

        // Crear elementos para cada arma
        for (int i = 0; i < armas.size(); i++) {
            // Texto del arma con daño
            Text textoArma;
            textoArma.setFont(*fuente);
            string infoArma = to_string(i + 1) + ". " + armas[i].nombre
                + " (Dmg: " + to_string(armas[i].dano) + ")";
            textoArma.setString(infoArma);
            textoArma.setCharacterSize(18);
            textoArma.setFillColor(Color::White);
            textoArma.setPosition(x + 50, y + 120 + i * 40);
            textosArmas.push_back(textoArma);

            // Botón de eliminar
            RectangleShape boton;
            boton.setSize(Vector2f(25, 25));
            boton.setFillColor(Color(200, 50, 50));
            boton.setOutlineThickness(1);
            boton.setOutlineColor(Color::White);
            boton.setPosition(x + anchoVentana - 40, y + 120 + i * 40);
            botonesEliminar.push_back(boton);

            // Botón para equipar arma
            RectangleShape botonEquipar;
            botonEquipar.setSize(Vector2f(80, 25));
            botonEquipar.setFillColor(Color(50, 150, 200));
            botonEquipar.setOutlineThickness(1);
            botonEquipar.setOutlineColor(Color::White);
            botonEquipar.setPosition(x + anchoVentana - 130, y + 120 + i * 40);
            botonesEquipar.push_back(botonEquipar);

            // Texto del botón
            Text textoBoton;
            textoBoton.setFont(*fuente);
            textoBoton.setString("Equipar");
            textoBoton.setCharacterSize(14);
            textoBoton.setFillColor(Color::White);
            FloatRect boundBoton = textoBoton.getLocalBounds();
            textoBoton.setPosition(x + anchoVentana - 125 + (80 - boundBoton.width) / 2,
                y + 120 + i * 40 + 3);
            textosBotones.push_back(textoBoton);
        }

        // Mostrar mensaje si está vacía
        if (armas.empty()) {
            Text textoVacio;
            textoVacio.setFont(*fuente);
            textoVacio.setString("La mochila está vacía");
            textoVacio.setCharacterSize(24);
            textoVacio.setFillColor(Color(150, 150, 150));
            textoVacio.setPosition(x + (anchoVentana - textoVacio.getLocalBounds().width) / 2,
                y + altoVentana / 2);
            textosArmas.push_back(textoVacio);
        }
    }

    // Dibujar la interfaz
    void Dibujar(RenderWindow& window) {
        if (!visible) return;

        window.draw(fondo);
        window.draw(textoMochila);
        window.draw(textoCapacidad);

        // Dibujar textos de armas
        for (const auto& texto : textosArmas) {
            window.draw(texto);
        }

        // Dibujar botones de eliminar y equipar
        for (int i = 0; i < botonesEliminar.size(); i++) {
            window.draw(botonesEliminar[i]);

            if (i < botonesEquipar.size()) {
                window.draw(botonesEquipar[i]);
                if (i < textosBotones.size()) {
                    window.draw(textosBotones[i]);
                }
            }

            // Dibujar "X" en el botón de eliminar
            Text textoX;
            textoX.setFont(*fuente);
            textoX.setString("X");
            textoX.setCharacterSize(16);
            textoX.setFillColor(Color::White);
            FloatRect bounds = botonesEliminar[i].getGlobalBounds();
            textoX.setPosition(bounds.left + 8, bounds.top + 4);
            window.draw(textoX);
        }

        // Dibujar selector de destino si está activo
        if (mostradorAliados && party) {
            float x = fondo.getPosition().x;
            float y = fondo.getPosition().y;

            RectangleShape panelDestino;
            panelDestino.setSize(Vector2f(200, 150 + party->obtenerNumCompaneros() * 40));
            panelDestino.setFillColor(Color(40, 40, 80, 250));
            panelDestino.setOutlineThickness(2);
            panelDestino.setOutlineColor(Color::Yellow);
            panelDestino.setPosition(x + 50, y + 120);
            window.draw(panelDestino);

            Text textoSelecciona;
            textoSelecciona.setFont(*fuente);
            textoSelecciona.setString("Equipar a:");
            textoSelecciona.setCharacterSize(16);
            textoSelecciona.setFillColor(Color::Yellow);
            textoSelecciona.setPosition(x + 60, y + 130);
            window.draw(textoSelecciona);

            // Botón para jugador
            RectangleShape botoJugador;
            botoJugador.setSize(Vector2f(150, 30));
            botoJugador.setFillColor(Color(80, 80, 150));
            botoJugador.setOutlineThickness(1);
            botoJugador.setOutlineColor(Color::White);
            botoJugador.setPosition(x + 60, y + 160);
            window.draw(botoJugador);

            Text textoJugador;
            textoJugador.setFont(*fuente);
            textoJugador.setString("Jugador");
            textoJugador.setCharacterSize(14);
            textoJugador.setFillColor(Color::White);
            textoJugador.setPosition(x + 80, y + 165);
            window.draw(textoJugador);

            // Botones para aliados
            for (int i = 0; i < party->obtenerNumCompaneros(); i++) {
                RectangleShape botoAliadoRect;
                botoAliadoRect.setSize(Vector2f(150, 30));
                botoAliadoRect.setFillColor(Color(80, 80, 150));
                botoAliadoRect.setOutlineThickness(1);
                botoAliadoRect.setOutlineColor(Color::White);
                botoAliadoRect.setPosition(x + 60, y + 200 + i * 40);
                window.draw(botoAliadoRect);

                Text textoAliado;
                textoAliado.setFont(*fuente);
                textoAliado.setString(party->obtenerCompanero(i)->getNombre());
                textoAliado.setCharacterSize(14);
                textoAliado.setFillColor(Color::White);
                textoAliado.setPosition(x + 70, y + 205 + i * 40);
                window.draw(textoAliado);
            }
        }
    }
};
#endif // MOCHILA_H