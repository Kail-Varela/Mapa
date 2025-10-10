#ifndef MOCHILA_H
#define MOCHILA_H

#include "Armas.h"
#include <vector>
#include <string>
#include <iostream>
#include <SFML/Graphics.hpp>

using namespace std;
using namespace sf;

class Mochila {
private:
    vector<Arma> armas;
    int capacidadMaxima;

    // Elementos gráficos
    RectangleShape fondo;
    Text textoMochila;
    Text textoCapacidad;
    vector<Text> textosArmas;
    vector<RectangleShape> botonesEliminar;
    Font* fuente;

    // Constantes de diseño
    float anchoVentana;
    float altoVentana;
    bool visible;

public:
    Mochila(int capacidad = 10, Font* font = nullptr)
        : capacidadMaxima(capacidad), fuente(font), visible(false) {

        // Configurar elementos gráficos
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
            cout << "✓ " << arma.nombre << " agregada a la mochila! (Daño: "
                << arma.dano << ")" << endl;
            ActualizarInterfaz();
        }
        else {
            cout << "✗ ¡La mochila está llena! No puedes cargar más armas." << endl;
        }
    }

    // Remover arma de la mochila
    void RemoverArma(int indice) {
        if (indice >= 0 && indice < armas.size()) {
            cout << "✓ " << armas[indice].nombre << " removida de la mochila." << endl;
            armas.erase(armas.begin() + indice);
            ActualizarInterfaz();
        }
        else {
            cout << "✗ Índice inválido." << endl;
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

    // Verificar si la mochila está llena
    bool EstaLlena() const {
        return armas.size() >= capacidadMaxima;
    }

    // Vaciar la mochila
    void VaciarMochila() {
        armas.clear();
        cout << "La mochila ha sido vaciada." << endl;
        ActualizarInterfaz();
    }

    // Manejar eventos del mouse
    void ManejarEvento(const Event& event, const RenderWindow& window) {
        if (!visible) return;

        if (event.type == Event::MouseButtonPressed) {
            if (event.mouseButton.button == Mouse::Left) {
                Vector2f mousePos = window.mapPixelToCoords(
                    Vector2i(event.mouseButton.x, event.mouseButton.y));

                // Verificar clic en botones de eliminar
                for (int i = 0; i < botonesEliminar.size(); i++) {
                    if (botonesEliminar[i].getGlobalBounds().contains(mousePos)) {
                        RemoverArma(i);
                        break;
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

        // Crear elementos para cada arma
        for (int i = 0; i < armas.size(); i++) {
            // Texto del arma con daño y precio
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

        // Dibujar botones de eliminar
        for (const auto& boton : botonesEliminar) {
            window.draw(boton);

            // Dibujar "X" en el botón
            Text textoX;
            textoX.setFont(*fuente);
            textoX.setString("X");
            textoX.setCharacterSize(16);
            textoX.setFillColor(Color::White);
            FloatRect bounds = boton.getGlobalBounds();
            textoX.setPosition(bounds.left + 8, bounds.top + 4);
            window.draw(textoX);
        }
    }

    // Mostrar información en consola (para compatibilidad)
    void MostrarArmas() const {
        cout << "\n--- MOCHILA ---" << endl;
        if (armas.empty()) {
            cout << "La mochila está vacía." << endl;
        }
        else {
            for (int i = 0; i < armas.size(); i++) {
                cout << i + 1 << ". " << armas[i].nombre
                    << " | Daño: " << armas[i].dano
                    << " | Precio: " << armas[i].precio << endl;
            }
        }
        cout << "Espacio: " << armas.size() << "/" << capacidadMaxima << endl;
        cout << "---------------\n" << endl;
    }
};
#endif // MOCHILA_H