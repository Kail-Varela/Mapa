#ifndef COMBATE_H
#define COMBATE_H

#include <SFML/Graphics.hpp>
#include <map>
#include "Jugador.h"
#include "Enemigo.h"
#include "Party.h"
#include "Dados.h"

using namespace std;
using namespace sf;

class SistemaCombate {
public:
    Jugador* jugador;
    Party* party;
    Enemigo* enemigos[3]; // Hasta 3 enemigos simultáneamente
    int cantidadEnemigos;
    Font* fuente;
    bool esCombateBoss; // 🔹 Nuevo flag para distinguir combate de boss

    enum EstadoCombateInterno {
        INICIANDO,
        TURNO_JUGADOR,
        TURNO_ENEMIGO,
        VICTORIA,
        DERROTA
    };

    EstadoCombateInterno estado;

    // Interfaz textual
    RectangleShape fondoCombate;
    Text textoEstado;
    Text textoPartyEstado;
    Text textoEnemigosEstado;

    //  Sprites y texturas visuales
    Texture texturaJugador;
    Sprite spriteJugador;

    map<string, Texture> texturasAliados;
    vector<Sprite> spritesAliados;

    map<string, Texture> texturasEnemigos;
    vector<Sprite> spritesEnemigos;

    SistemaCombate(Jugador* j, Party* p, Font* f)
        : jugador(j), party(p), fuente(f), cantidadEnemigos(0),
        estado(INICIANDO), esCombateBoss(false) {

        for (int i = 0; i < 3; i++) enemigos[i] = nullptr;

        // Fondo del combate
        fondoCombate.setSize(Vector2f(1600.f, 900.f));
        fondoCombate.setFillColor(Color(0, 0, 0, 200));

        // Textos
        if (fuente) {
            textoEstado.setFont(*fuente);
            textoEstado.setCharacterSize(24);
            textoEstado.setFillColor(Color::White);
            textoEstado.setPosition(380.f, 770.f);

            textoPartyEstado.setFont(*fuente);
            textoPartyEstado.setCharacterSize(18);
            textoPartyEstado.setFillColor(Color::Green);
            textoPartyEstado.setPosition(380.f, 200.f);

            textoEnemigosEstado.setFont(*fuente);
            textoEnemigosEstado.setCharacterSize(18);
            textoEnemigosEstado.setFillColor(Color::Red);
            textoEnemigosEstado.setPosition(1000.f, 200.f);
        }

        // Cargar sprites base
        texturaJugador.loadFromFile("Derecha1.png");
        spriteJugador.setTexture(texturaJugador);
        spriteJugador.setScale(3.0f, 3.0f);
        spriteJugador.setPosition(450.f, 550.f);

        // Precargar texturas
        CargarTexturasAliados();
        CargarTexturasEnemigos();
    }

    // =====================================================
    //  CARGA DE TEXTURAS
    // =====================================================
    void CargarTexturasAliados() {
        texturasAliados.clear();
        vector<pair<string, string>> rutas = {
            {"Garen",  "Aliado2.png"},
            {"Apolo",  "Aliado1.png"},
            {"Pucci",  "Aliado3.png"}
        };

        for (auto& [nombre, ruta] : rutas) {
            if (!texturasAliados[nombre].loadFromFile(ruta)) {
                cout << "⚠️ Error cargando textura de aliado: " << ruta << endl;
                texturasAliados[nombre].loadFromFile("Aliado1.png");
            }
        }
    }

    void CargarTexturasEnemigos() {
        texturasEnemigos.clear();
        vector<pair<string, string>> rutas = {
            {"Zombie", "Ziz.png"},
            {"Esqueleto", "Eiz.png"},
            {"Cultista", "Siz.png"},
            {"Boss", "Liz.png"} // 👑 Boss
        };

        for (auto& [nombre, ruta] : rutas) {
            if (!texturasEnemigos[nombre].loadFromFile(ruta)) {
                cout << "⚠️ Error cargando textura de enemigo: " << ruta << endl;
                texturasEnemigos[nombre].loadFromFile("Liz.png");
            }
        }
    }

    // =====================================================
    // 🔹 ACTUALIZACIÓN DE SPRITES
    // =====================================================
    void ActualizarSprites() {
        // ⚠️ Evitar reemplazar sprites si es combate de Boss
        if (esCombateBoss) {
            cout << "⚠️ Combate Boss activo: no se regeneran sprites." << endl;
            return;
        }

        // Jugador
        spriteJugador.setPosition(500.f, 470.f);

        // Aliados
        spritesAliados.clear();
        if (party) {
            for (int i = 0; i < party->obtenerNumCompaneros(); i++) {
                auto aliado = party->obtenerCompanero(i);
                string nombre = aliado->getNombre();

                Sprite s;
                if (texturasAliados.count(nombre))
                    s.setTexture(texturasAliados[nombre]);
                else
                    s.setTexture(texturasAliados["Apolo"]);

                s.setScale(2.5f, 2.5f);
                s.setPosition(380.f + i * 100.f, 600.f);
                spritesAliados.push_back(s);
            }
        }

        // Enemigos normales
        spritesEnemigos.clear();
        for (int i = 0; i < cantidadEnemigos; i++) {
            auto enemigo = enemigos[i];
            if (!enemigo) continue;

            string nombre = enemigo->nombre;
            Sprite e;

            if (texturasEnemigos.count(nombre)) {
                e.setTexture(texturasEnemigos[nombre]);
            }
            else {
                vector<string> tipos = { "Zombie", "Esqueleto", "Cultista" };
                string tipoAleatorio = tipos[rand() % tipos.size()];
                e.setTexture(texturasEnemigos[tipoAleatorio]);
            }

            e.setScale(3.0f, 3.0f);
            e.setPosition(1000.f + i * 100.f, 570.f);
            spritesEnemigos.push_back(e);
        }

        cout << "✅ Sprites actualizados ("
            << spritesAliados.size() << " aliados, "
            << spritesEnemigos.size() << " enemigos)" << endl;
    }

    // =====================================================
    // 🔹 COMBATE NORMAL
    // =====================================================
    void IniciarCombate() {
        if (estado != INICIANDO)
            return;

        if (cantidadEnemigos == 0) {
            estado = VICTORIA;
            textoEstado.setString("NO HAY ENEMIGOS");
            return;
        }

        ActualizarSprites();
        textoEstado.setString("COMBATE INICIADO");
        estado = (rand() % 2 == 0) ? TURNO_JUGADOR : TURNO_ENEMIGO;
        textoEstado.setString(
            estado == TURNO_JUGADOR ? "TURNO DEL JUGADOR" : "TURNO DE LOS ENEMIGOS");
    }

    // =====================================================
    // 🔹 COMBATE DEL BOSS
    // =====================================================
    void IniciarCombateBoss() {
        esCombateBoss = true;
        estado = INICIANDO;
        cantidadEnemigos = 1;

        // Fondo completamente negro
        fondoCombate.setFillColor(Color::Black);

        // Limpiar sprites enemigos
        spritesEnemigos.clear();

        // Crear sprite Boss
        Sprite bossSprite;
        if (texturasEnemigos.count("Boss")) {
            bossSprite.setTexture(texturasEnemigos["Boss"]);
        }
        else {
            cout << "⚠️ Textura del Boss no encontrada, usando Esqueleto.\n";
            bossSprite.setTexture(texturasEnemigos["Esqueleto"]);
        }

        bossSprite.setScale(4.0f, 4.0f);
        bossSprite.setPosition(950.f, 450.f);
        spritesEnemigos.push_back(bossSprite);

        // Jugador y aliados
        spriteJugador.setPosition(500.f, 470.f);
        spritesAliados.clear();
        if (party) {
            for (int i = 0; i < party->obtenerNumCompaneros(); i++) {
                auto aliado = party->obtenerCompanero(i);
                string nombre = aliado->getNombre();
                Sprite s;
                if (texturasAliados.count(nombre))
                    s.setTexture(texturasAliados[nombre]);
                else
                    s.setTexture(texturasAliados["Apolo"]);
                s.setScale(2.5f, 2.5f);
                s.setPosition(380.f + i * 100.f, 600.f);
                spritesAliados.push_back(s);
            }
        }

        textoEstado.setString("¡El Arcángel Lurovia ha aparecido!");
        estado = TURNO_JUGADOR;

        cout << "✅ Combate Boss iniciado - Sprite cargado correctamente" << endl;
    }

    // =====================================================
    // 🔹 TURNOS DE COMBATE
    // =====================================================
    void TurnoJugador() {
        if (cantidadEnemigos == 0) {
            estado = VICTORIA;
            textoEstado.setString("¡VICTORIA!");
            return;
        }

        if (party->obtenerNumCompaneros() > 0) {
            int indiceAliado = rand() % (party->obtenerNumCompaneros() + 1);
            if (indiceAliado < party->obtenerNumCompaneros()) {
                auto aliado = party->obtenerCompanero(indiceAliado);
                int dano = aliado->getDano();
                int indiceEnemigo = rand() % cantidadEnemigos;
                if (enemigos[indiceEnemigo]) {
                    enemigos[indiceEnemigo]->vida -= dano;
                    textoEstado.setString(aliado->getNombre() + " ataca a " +
                        enemigos[indiceEnemigo]->nombre + " (" +
                        to_string(dano) + " daño)");
                }
            }
            else {
                int dano = jugador->ataque;
                int indiceEnemigo = rand() % cantidadEnemigos;
                if (enemigos[indiceEnemigo]) {
                    enemigos[indiceEnemigo]->vida -= dano;
                    textoEstado.setString("Jugador ataca a " +
                        enemigos[indiceEnemigo]->nombre + " (" +
                        to_string(dano) + " daño)");
                }
            }
        }
        else {
            int dano = jugador->ataque;
            int indiceEnemigo = rand() % cantidadEnemigos;
            if (enemigos[indiceEnemigo]) {
                enemigos[indiceEnemigo]->vida -= dano;
                textoEstado.setString("Jugador ataca (" + to_string(dano) + " daño)");
            }
        }

        bool ganamos = true;
        for (int i = 0; i < cantidadEnemigos; i++)
            if (enemigos[i] && enemigos[i]->vida > 0)
                ganamos = false;

        estado = ganamos ? VICTORIA : TURNO_ENEMIGO;
        if (ganamos) textoEstado.setString("¡VICTORIA!");
    }

    void TurnoEnemigo() {
        if (cantidadEnemigos == 0) {
            estado = TURNO_JUGADOR;
            return;
        }

        for (int i = 0; i < cantidadEnemigos; i++) {
            if (enemigos[i] && enemigos[i]->vida > 0) {
                int dano = enemigos[i]->ataque;
                if (party->obtenerNumCompaneros() > 0 && rand() % 2 == 0) {
                    int indiceAliado = rand() % party->obtenerNumCompaneros();
                    auto aliado = party->obtenerCompanero(indiceAliado);
                    textoEstado.setString(enemigos[i]->nombre + " ataca a " +
                        aliado->getNombre() + " (" + to_string(dano) + " daño)");
                }
                else {
                    jugador->recibirDaño(dano);
                    textoEstado.setString(enemigos[i]->nombre + " ataca al jugador (" +
                        to_string(dano) + " daño)");
                }
            }
        }

        if (jugador->vida <= 0) {
            estado = DERROTA;
            textoEstado.setString("¡DERROTA!");
        }
        else estado = TURNO_JUGADOR;
    }

    // =====================================================
    // 🔹 CICLO DE ACTUALIZACIÓN
    // =====================================================
    void Actualizar() {
        if (estado == VICTORIA || estado == DERROTA)
            return;

        switch (estado) {
        case INICIANDO: IniciarCombate(); break;
        case TURNO_JUGADOR: TurnoJugador(); break;
        case TURNO_ENEMIGO: TurnoEnemigo(); break;
        default: break;
        }

        ActualizarUIEstados();
    }

    void ActualizarUIEstados() {
        string estadoParty = "PARTY:\nJugador - Vida: " + to_string(jugador->vida) + "\n";
        for (int i = 0; i < party->obtenerNumCompaneros(); i++) {
            auto aliado = party->obtenerCompanero(i);
            estadoParty += aliado->getNombre() + " - Vida: " +
                to_string(aliado->getVida()) + "\n";
        }
        textoPartyEstado.setString(estadoParty);

        string estadoEnemigos = "ENEMIGOS:\n";
        for (int i = 0; i < cantidadEnemigos; i++) {
            if (enemigos[i] && enemigos[i]->vida > 0)
                estadoEnemigos += enemigos[i]->nombre + " - Vida: " +
                to_string(enemigos[i]->vida) + "\n";
        }
        textoEnemigosEstado.setString(estadoEnemigos);
    }

    void Dibujar(RenderWindow& window) {
        window.draw(fondoCombate);
        window.draw(spriteJugador);
        for (auto& a : spritesAliados) window.draw(a);
        for (auto& e : spritesEnemigos) window.draw(e);
        window.draw(textoEstado);
        window.draw(textoPartyEstado);
        window.draw(textoEnemigosEstado);
    }

    bool CombateTerminado() {
        if (estado == VICTORIA || estado == DERROTA) {
            esCombateBoss = false; // 🔁 reset
            return true;
        }
        return false;
    }

    ~SistemaCombate() {
        for (int i = 0; i < 3; i++)
            if (enemigos[i]) delete enemigos[i];
    }
};

#endif // COMBATE_H
