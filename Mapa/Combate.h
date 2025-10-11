#include <SFML/Graphics.hpp>
#include "Jugador.h"
#include "Enemigo.h"
#include "Party.h"
#include "Dados.h"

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

class SistemaCombate {
public:
    Jugador* jugador;
    Party* party;
    Enemigo* enemigos[3]; // Hasta 3 enemigos simultáneamente
    int cantidadEnemigos;
    Font* fuente;

    enum EstadoCombate {
        INICIANDO,
        TURNO_JUGADOR,
        TURNO_ENEMIGO,
        VICTORIA,
        DERROTA
    };

    EstadoCombate estado;

    // Interfaz gráfica
    RectangleShape fondoCombate;
    Text textoEstado;
    vector<Text> logCombate;
    Text textoPartyEstado;
    Text textoEnemigosEstado;



    SistemaCombate(Jugador* j, Party* p, Font* f)
        : jugador(j), party(p), fuente(f), cantidadEnemigos(0), estado(INICIANDO) {

        // Inicializar enemigos a nullptr
        for (int i = 0; i < 3; i++) {
            enemigos[i] = nullptr;
        }

        if (fuente) {
            textoEstado.setFont(*fuente);
            textoEstado.setCharacterSize(24);
            textoEstado.setFillColor(Color::White);
            textoEstado.setPosition(100.f, 50.f);

            textoPartyEstado.setFont(*fuente);
            textoPartyEstado.setCharacterSize(18);
            textoPartyEstado.setFillColor(Color::Green);
            textoPartyEstado.setPosition(100.f, 100.f);

            textoEnemigosEstado.setFont(*fuente);
            textoEnemigosEstado.setCharacterSize(18);
            textoEnemigosEstado.setFillColor(Color::Red);
            textoEnemigosEstado.setPosition(900.f, 100.f);
        }

        // Fondo del combate
        fondoCombate.setSize(Vector2f(1600.f, 900.f));
        fondoCombate.setFillColor(Color(0, 0, 0, 200));

        // NO llamar IniciarCombate() aquí - se llamará en Actualizar()
    }

    void IniciarCombate() {
        if (estado != INICIANDO) {
            return; // Ya se inició
        }

        if (cantidadEnemigos == 0) {
            estado = VICTORIA;
            textoEstado.setString("NO HAY ENEMIGOS");
            return;
        }

        textoEstado.setString("COMBATE INICIADO");

        // Determinar quién comienza (50/50)
        if (rand() % 2 == 0) {
            estado = TURNO_JUGADOR;
            textoEstado.setString("TURNO DEL JUGADOR");
        }
        else {
            estado = TURNO_ENEMIGO;
            textoEstado.setString("TURNO DE LOS ENEMIGOS");
        }
    }

    void TurnoJugador() {
        // PROTECCIÓN CRÍTICA
        if (cantidadEnemigos == 0) {
            estado = VICTORIA;
            textoEstado.setString("¡VICTORIA! No hay enemigos");
            return;
        }

        if (party->obtenerNumCompaneros() > 0) {
            // Seleccionar aliado aleatorio
            int indiceAliado = rand() % (party->obtenerNumCompaneros() + 1);

            if (indiceAliado < party->obtenerNumCompaneros()) {
                auto aliado = party->obtenerCompanero(indiceAliado);
                int dano = aliado->getDano();

                // Seleccionar enemigo aleatorio
                int indiceEnemigo = rand() % cantidadEnemigos;
                if (enemigos[indiceEnemigo]) {
                    enemigos[indiceEnemigo]->vida -= dano;

                    textoEstado.setString(aliado->getNombre() + " ataca a " +
                        enemigos[indiceEnemigo]->nombre + " por " + to_string(dano) + " de daño");
                }
            }
            else {
                // Ataca el jugador
                int dano = jugador->ataque;
                int indiceEnemigo = rand() % cantidadEnemigos;
                if (enemigos[indiceEnemigo]) {
                    enemigos[indiceEnemigo]->vida -= dano;

                    textoEstado.setString("Jugador ataca a " +
                        enemigos[indiceEnemigo]->nombre + " por " + to_string(dano) + " de daño");
                }
            }
        }
        else {
            // Solo el jugador
            int dano = jugador->ataque;
            int indiceEnemigo = rand() % cantidadEnemigos;
            if (enemigos[indiceEnemigo]) {
                enemigos[indiceEnemigo]->vida -= dano;

                textoEstado.setString("Jugador ataca por " + to_string(dano) + " de daño");
            }
        }

        // Verificar si ganamos
        bool ganamos = true;
        for (int i = 0; i < cantidadEnemigos; i++) {
            if (enemigos[i] && enemigos[i]->vida > 0) {
                ganamos = false;
                break;
            }
        }

        if (ganamos) {
            estado = VICTORIA;
            textoEstado.setString("¡VICTORIA! Has derrotado a todos los enemigos");
        }
        else {
            estado = TURNO_ENEMIGO;
        }
    }

    void TurnoEnemigo() {
        // PROTECCIÓN CRÍTICA
        if (cantidadEnemigos == 0) {
            estado = TURNO_JUGADOR;
            return;
        }

        for (int i = 0; i < cantidadEnemigos; i++) {
            if (enemigos[i] && enemigos[i]->vida > 0) {
                int dano = enemigos[i]->ataque;

                // Seleccionar objetivo aleatorio
                if (party->obtenerNumCompaneros() > 0 && rand() % 2 == 0) {
                    int indiceAliado = rand() % party->obtenerNumCompaneros();
                    auto aliado = party->obtenerCompanero(indiceAliado);
                    // TODO: aliado->recibirDano(dano);
                    textoEstado.setString(enemigos[i]->nombre + " ataca a " + aliado->getNombre());
                }
                else {
                    jugador->recibirDaño(dano);
                    textoEstado.setString(enemigos[i]->nombre + " ataca al jugador por " + to_string(dano) + " de daño");
                }
            }
        }

        if (jugador->vida <= 0) {
            estado = DERROTA;
            textoEstado.setString("¡DERROTA! Has sido derrotado");
        }
        else {
            estado = TURNO_JUGADOR;
        }
    }

    void Actualizar() {
        // Solo procesar si el combate NO ha terminado
        if (estado == VICTORIA || estado == DERROTA) {
            return;
        }

        switch (estado) {
        case INICIANDO:
            IniciarCombate();
            break;
        case TURNO_JUGADOR:
            TurnoJugador();
            break;
        case TURNO_ENEMIGO:
            TurnoEnemigo();
            break;
        default:
            break;
        }

        ActualizarUIEstados();
    }

    void ActualizarUIEstados() {
        // Mostrar estado de la party
        string estadoParty = "PARTY:\n";
        estadoParty += "Jugador - Vida: " + to_string(jugador->vida) + "\n";
        for (int i = 0; i < party->obtenerNumCompaneros(); i++) {
            auto aliado = party->obtenerCompanero(i);
            estadoParty += aliado->getNombre() + " - Vida: " + to_string(aliado->getVida()) + "\n";
        }
        textoPartyEstado.setString(estadoParty);

        // Mostrar estado de enemigos
        string estadoEnemigos = "ENEMIGOS:\n";
        for (int i = 0; i < cantidadEnemigos; i++) {
            if (enemigos[i] && enemigos[i]->vida > 0) {
                estadoEnemigos += enemigos[i]->nombre + " - Vida: " + to_string(enemigos[i]->vida) + "\n";
            }
        }
        textoEnemigosEstado.setString(estadoEnemigos);
    }

    void Dibujar(RenderWindow& window) {
        window.draw(fondoCombate);
        window.draw(textoEstado);
        window.draw(textoPartyEstado);
        window.draw(textoEnemigosEstado);
    }

    bool CombateTerminado() {
        return (estado == VICTORIA || estado == DERROTA);
    }

    ~SistemaCombate() {
        for (int i = 0; i < 3; i++) {
            if (enemigos[i]) delete enemigos[i];
        }
    }
};
