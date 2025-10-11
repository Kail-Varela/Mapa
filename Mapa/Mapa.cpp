#include <SFML/Graphics.hpp>
#include "paths.h"
#include "Matriz.h"
#include "Fondos.h"
#include "Cofre.h"
#include "Combate.h"
#include "Guardador.h"
#include "Taberna.h"

using namespace std;
using namespace sf;

// Variables globales para el sistema de dados
enum EstadoDado {
    ESPERANDO_TIRAR,
    MOVIENDO_DADO1,
    MOVIENDO_DADO2,
    TURNO_COMPLETADO
};

EstadoDado estadoActual = ESPERANDO_TIRAR;
int movimientosRestantesDado1 = 0;
int movimientosRestantesDado2 = 0;
char direccionActualDado1 = '\0';
char direccionActualDado2 = '\0';

// Variables para límite de tiradas
const int MAX_TIRADAS_POR_NIVEL = 10;
int tiradasRestantes = MAX_TIRADAS_POR_NIVEL;

// Variables para controlar velocidad de movimiento
Clock relojMovimiento;
const float DELAY_MOVIMIENTO = 0.3f;

// Función para cargar nivel según el número
void CargarNivel(vector<vector<int>>& nivel, int numeroNivel) {
    nivel = CrearMatriz();
    switch (numeroNivel) {
    case 1:
        LlenarMatrizL1(nivel);
		break;
    case 2:
        LlenarMatrizL2(nivel);
		break;
    case 3:
		LlenarMatrizL3(nivel);
		break;
    case 4:
        LlenarMatrizL4(nivel);
		break;
    case 5:
        LlenarMatrizL5(nivel);
        break;
    }
}

// Función para validar si el movimiento es posible
bool MovimientoValido(int jY, int jX, char direccion) {
    switch (direccion) {
    case 'w': return jY > 0;
    case 's': return jY < 9;
    case 'a': return jX > 0;
    case 'd': return jX < 9;
    default: return false;
    }
}

// Función para realizar un movimiento
void RealizarMovimiento(vector<vector<int>>& TpjM, vector<vector<int>>& vision,
    int& jY, int& jX, char direccion, Texture Tpj[9],
    Texture TpjA[9], Texture TpjAb[9], Texture TpjD[9], Texture TpjI[9]) {
    movimientojugador(TpjM, jY, jX, direccion);
    MoverVision(vision, jY, jX, direccion);

    switch (direccion) {
    case 'w':
        std::copy(TpjA, TpjA + 9, Tpj);
        break;
    case 's':
        std::copy(TpjAb, TpjAb + 9, Tpj);
        break;
    case 'd':
        std::copy(TpjD, TpjD + 9, Tpj);
        break;
    case 'a':
        std::copy(TpjI, TpjI + 9, Tpj);
        break;
    }
}

// Función para verificar enemigo después del movimiento

bool VerificarEnemigo(vector<vector<int>>& NivelActivo, vector<vector<int>>& vision, int jY, int jX) {
    if (NivelActivo[jY][jX] == 4 && vision[jY][jX] == 1) {
        NivelActivo[jY][jX] = 0;
        return true;
    }
    return false;
}

bool VerificarBoss(vector<vector<int>>& NivelActivo, vector<vector<int>>& vision, int jY, int jX) {
    if (NivelActivo[jY][jX] == -4 && vision[jY][jX] == 1) {
        NivelActivo[jY][jX] = 0; // elimina la casilla del boss tras entrar al combate
        return true;
    }
    return false;
}

// Función para procesar eventos al final del movimiento completo
void ProcesarEventosCasilla(vector<vector<int>>& NivelActivo, int jY, int jX,
    Jugador& jugador, Taberna& taberna, int nivelActual, int& jXpos, int& jYpos,
    Mochila& mochila, Party& party) {
    int resultado = validacionNo(NivelActivo, jY, jX);
    if (resultado == 1) {
        NivelActivo[jY][jX] = 0;
        Cofre cofre(&mochila, nivelActual, &jugador);
        cofre.AbrirCofre();
        cout << "¡Has abierto un cofre!" << endl;
    }
    else if (resultado == 2) {
        cout << "¡Bienvenido a la taberna!" << endl;
        taberna.Mostrar();
        taberna.CentrarEnPantalla(1600, 900);
        NivelActivo[jY][jX] = 0;
        jugador.vida = jugador.vidaTotal;
    }
    else if (resultado == 4) {
        cout << "Guardando partida..." << endl;
        NivelActivo[jY][jX] = 0;
        Guardador::Guardar("savegame.txt", nivelActual, jXpos, jYpos, jugador, mochila, party);
        cout << "¡Partida guardada!" << endl;
    }
}

char ObtenerDireccionOpuesta(char direccion) {
    switch (direccion) {
    case 'w': return 's';
    case 's': return 'w';
    case 'a': return 'd';
    case 'd': return 'a';
    default: return '\0';
    }
}

bool IntentarMovimiento(vector<vector<int>>& TpjM, vector<vector<int>>& vision,
    int& jY, int& jX, char& direccionActual,
    Texture Tpj[9], Texture TpjA[9], Texture TpjAb[9],
    Texture TpjD[9], Texture TpjI[9]) {

    if (MovimientoValido(jY, jX, direccionActual)) {
        RealizarMovimiento(TpjM, vision, jY, jX, direccionActual,
            Tpj, TpjA, TpjAb, TpjD, TpjI);
        return true;
    }

    char direccionOpuesta = ObtenerDireccionOpuesta(direccionActual);
    if (direccionOpuesta != '\0' && MovimientoValido(jY, jX, direccionOpuesta)) {
        cout << "¡Golpeaste una pared! Rebotando en dirección opuesta: " << direccionOpuesta << endl;
        direccionActual = direccionOpuesta;
        RealizarMovimiento(TpjM, vision, jY, jX, direccionOpuesta,
            Tpj, TpjA, TpjAb, TpjD, TpjI);
        return true;
    }

    cout << "¡No hay espacio para rebote! Movimiento bloqueado." << endl;
    return false;
}

Jugador jugador;

int main() {

    AssetManager assets("assets");

    // Cargar fuente
    sf::Font font;
    string fontPath = assets.getFontPath("Minecraft.ttf");
    cout << "Intentando cargar fuente desde: " << fontPath << endl;
    cout << "Archivo existe: " << (fs::exists(fontPath) ? "SÍ" : "NO") << endl;

    if (!font.loadFromFile(fontPath)) {
        cerr << "✗ Error: No se pudo cargar la fuente desde: " << fontPath << endl;
        cerr << "Intentando con fuente del sistema..." << endl;

        vector<string> fontsPrueba = {
            "C:\\Windows\\Fonts\\arial.ttf",
            "C:\\Windows\\Fonts\\Arial.ttf",
            "C:\\Windows\\Fonts\\arial.TTF"
        };

        bool fontCargada = false;
        for (const auto& rutaFuente : fontsPrueba) {
            if (font.loadFromFile(rutaFuente)) {
                cout << "✓ Fuente cargada desde: " << rutaFuente << endl;
                fontCargada = true;
                break;
            }
        }

        if (!fontCargada) {
            return -1;
        }
    }
    else {
        cout << "✓ Fuente cargada correctamente desde: " << fontPath << endl;
    }

    
    Party* party = new Party(nullptr);

    
    Mochila mochila(jugador, party, 10, &font);
    mochila.CentrarEnPantalla(1600, 900);

    
    party->setInventario(&mochila);

    
    mochila.AgregarArma(Arma("Libro de hechizos para principiantes", 3, 1));


    // ============================================
    // SISTEMA DE SALVADO
    // ============================================
    Guardador::DatosGuardados datosGuardados;
    string archivoSavegame = "savegame.txt";
    bool cargarPartida = false;

    // Variables de nivel (declaradas aquí para usarlas en la carga)
    int nivelActual = 1;
    int jX = 0;
    int jY = 0;

    if (Guardador::ExisteArchivo(archivoSavegame)) {
        if (Guardador::Cargar(archivoSavegame, datosGuardados)) {
            cargarPartida = true;
            nivelActual = datosGuardados.nivel;
            jX = datosGuardados.posX;
            jY = datosGuardados.posY;
            jugador.vida = datosGuardados.vidaJugador;
            jugador.vidaTotal = datosGuardados.vidaTotalJugador;
            jugador.ataque = datosGuardados.ataqueJugador;
        }
    }

    // ============================================
    // CREAR TABERNA
    // ============================================
    Taberna taberna(party, &font);
    taberna.CentrarEnPantalla(1600, 900);

    // ============================================
    // CHEAT CODE 
    // ============================================
    bool godMode = false;
    if (godMode) {
        jugador.vida = 200;
        jugador.vidaTotal = 200;
        jugador.ataque = 50;
        cout << "Modo Dios ACTIVADO: Vida y Ataque máximos." << endl;

        if (party->hayEspacio()) {
            party->reclutarCompanero(make_shared<Companero>(Companero::CrearCompanero(0)));
        }
        if (party->hayEspacio()) {
            party->reclutarCompanero(make_shared<Companero>(Companero::CrearCompanero(1)));
        }
        if (party->hayEspacio()) {
            party->reclutarCompanero(make_shared<Companero>(Companero::CrearCompanero(2)));
        }

        mochila.AgregarArma(Arma("Excálibur", 25, 300));
        mochila.AgregarArma(Arma("Mjolnir", 26, 320));
        mochila.AgregarArma(Arma("Espada Mágica", 15, 150));
    }

    const int TOTAL_NIVELES = 5;

    // Sistema de combate
    bool enBatalla = false;
    SistemaCombate* sistemaCombate = nullptr;
    Enemigo* enemigoActual = nullptr;

    // Cofres
    Cofre cofre(&mochila, nivelActual, &jugador);

    //texturas de punto de guardado
    Texture TguardadoSprite;
    if (!TguardadoSprite.loadFromFile(assets.getTexturePath("Fogata.png"))) {
    }
    Sprite spriteGuardado;

    // crear matriz rango de vision
    vector<vector<int>> vision;
    vision = CrearMatriz();
    Rvision(vision);
    Texture Tvision;
    if (!Tvision.loadFromFile(assets.getTexturePath("vision.png"))) {
        cerr << "Error cargando: " << assets.getTexturePath("vision.png") << endl;
    }
    Sprite Svision;

    // Crear matriz para el nivel actual
    vector<vector<int>> NivelActivo;
    CargarNivel(NivelActivo, nivelActual);
    imprimirMatriz(NivelActivo);

    // Dimensiones
    int ventanaW = 1600;
    int ventanaH = 900;
    int gridW = 900;
    int gridH = 900;

    Texture TxHubiz;
    if (!TxHubiz.loadFromFile(assets.getTexturePath("iz.png"))) {
        cerr << "Error cargando: " << assets.getTexturePath("iz.png") << endl;
    }
    Sprite spriteHubiz;
    spriteHubiz.setTexture(TxHubiz);
    spriteHubiz.setPosition(0.f, 0.f);
    Texture TxHubde;
    if (!TxHubde.loadFromFile(assets.getTexturePath("de.png"))) {
        cerr << "Error cargando: " << assets.getTexturePath("de.png") << endl;
    }
    Sprite spriteHubde;
    spriteHubde.setTexture(TxHubde);
    spriteHubde.setPosition(1250.f, 0.f);

    int offsetX = (ventanaW - gridW) / 2;
    int offsetY = (ventanaH - gridH) / 2;

    int casillaW = 90;
    int casillaH = 90;

    Background grid;
    if (!grid.loadFromFile(assets.getTexturePath("grid.png"), Vector2u(900, 900))) {
        cerr << "Error cargando grid" << endl;
    }
    Background fondoCombate;
    if (!fondoCombate.loadFromFile(assets.getTexturePath("FC.png"), Vector2u(900, 900))) {
        cerr << "Error cargando fondo de combate" << endl;
    }

    // ============================================
    // TEXTURAS DE ENEMIGOS CON SKINS ALEATORIAS
    // ============================================
    vector<string> skinsEnemigos = {
        "Eiz.png",
        "Ziz.png",
        "Siz.png"
    };
   
	//Texturas del Boss
	Texture Tboss;
	if (!Tboss.loadFromFile(assets.getTexturePath("Liz.png"))) {
		cerr << "Error cargando: " << assets.getTexturePath("Liz.png") << endl;
	}
	Sprite spriteBoss;
	spriteBoss.setTexture(Tboss);




    vector<Texture> texturaEnemigos(skinsEnemigos.size());

    // Cargar todas las texturas de enemigos
    for (int i = 0; i < skinsEnemigos.size(); i++) {
        if (!texturaEnemigos[i].loadFromFile(assets.getTexturePath(skinsEnemigos[i]))) {
            cerr << "Error cargando: " << skinsEnemigos[i] << endl;
        }
    }

    // Matriz para recordar qué skin tiene cada enemigo
    vector<vector<int>> skinsPorPosicion(10, vector<int>(10, -1));

    // Asignar skins aleatorias a enemigos del nivel inicial
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (NivelActivo[i][j] == 4) { // Es un enemigo
                skinsPorPosicion[i][j] = rand() % skinsEnemigos.size();
            }
        }
    }

    Texture Tcofre, Ttaverna;
    Texture TpjA[9];
    Texture TpjAb[9];
    Texture TpjD[9];
    Texture TpjI[9];
    Texture Tpj[9];

    if (!Ttaverna.loadFromFile(assets.getTexturePath("Taverna.png"))) {
        cerr << "Error cargando taverna.png" << endl;
    }

    for (int i = 0; i < 9; i++) {
        string num = to_string(i + 1);
        if (!TpjA[i].loadFromFile(assets.getTexturePath("Arriba" + num + ".png"))) {
            cerr << "Error cargando Arriba" << num << ".png" << endl;
        }
        if (!TpjAb[i].loadFromFile(assets.getTexturePath("Abajo" + num + ".png"))) {
            cerr << "Error cargando Abajo" << num << ".png" << endl;
        }
        if (!TpjD[i].loadFromFile(assets.getTexturePath("Derecha" + num + ".png"))) {
            cerr << "Error cargando Derecha" << num << ".png" << endl;
        }
        if (!TpjI[i].loadFromFile(assets.getTexturePath("Izquierda" + num + ".png"))) {
            cerr << "Error cargando Izquierda" << num << ".png" << endl;
        }
        if (!Tpj[i].loadFromFile(assets.getTexturePath("Abajo1.png"))) {
            cerr << "Error cargando Abajo1.png" << endl;
        }
    }

    if (!Tcofre.loadFromFile(assets.getTexturePath("cofre.png"))) {
        cerr << "Error cargando cofre.png" << endl;
    }
    Sprite spriteCofre;
    Sprite sprite;
    Sprite spriteTaverna;
    Sprite spriteEnemigo;

    Texture dadoTextureR[6];
    Texture dadoTextureB[6];
    Sprite DadoRsprite;
    Sprite DadoBsprite;

    Texture Tmuro;
    if (!Tmuro.loadFromFile(assets.getTexturePath("Muro.png"))) {
        cerr << "Error cargando: " << assets.getTexturePath("Muro.png") << endl;
    }
    Sprite SmuroIz;
    SmuroIz.setTexture(Tmuro);
    SmuroIz.setPosition(335.f, 0.f);

    for (int i = 0; i < 6; i++) {
        string num = to_string(i + 1);
        if (!dadoTextureR[i].loadFromFile(assets.getTexturePath("Dados" + num + ".png"))) {
            cerr << "Error cargando: Dados" << num << ".png" << endl;
        }
        if (!dadoTextureB[i].loadFromFile(assets.getTexturePath("DadosB" + num + ".png"))) {
            cerr << "Error cargando: DadosB" << num << ".png" << endl;
        }
    }

    DadoRsprite.setScale(0.5f, 0.5f);
    DadoBsprite.setScale(0.5f, 0.5f);
    DadoRsprite.setPosition(1330.f, 700.f);
    DadoBsprite.setPosition(1430.f, 700.f);

    Text Cantidaddepasos;
    Cantidaddepasos.setFont(font);
    Cantidaddepasos.setCharacterSize(30);
    Cantidaddepasos.setFillColor(Color::White);
    Cantidaddepasos.setPosition(1470.f, 547.f);

    Text TextoNivel;
    TextoNivel.setFont(font);
    TextoNivel.setCharacterSize(40);
    TextoNivel.setFillColor(Color::White);
    TextoNivel.setPosition(1330.f, 110.f);

    Text Gold;
    Gold.setFont(font);
    Gold.setCharacterSize(50);
    Gold.setFillColor(Color::Black);

    Text VidaJugador;
    VidaJugador.setFont(font);
    VidaJugador.setCharacterSize(35);
    VidaJugador.setFillColor(Color::White);
    VidaJugador.setPosition(68.f, 740.f);

    Text TextoFase;
    TextoFase.setFont(font);
    TextoFase.setCharacterSize(25);
    TextoFase.setFillColor(Color::Yellow);
    TextoFase.setPosition(1330.f, 550.f);

    Text TextoTiradas;
    TextoTiradas.setFont(font);
    TextoTiradas.setCharacterSize(30);
    TextoTiradas.setFillColor(Color::White);
    TextoTiradas.setPosition(1330.f, 280.f);

    // ============================================
    // BOTONES
    // ============================================
    BotonCallBack Binventario(75.f, 245.f, 200, 50, "Inventario", font, 30, [&]() {
        if (mochila.EsVisible()) {
            mochila.Ocultar();
        }
        else {
            mochila.Mostrar();
        }
        });

    // Botón para guardar partida manualmente
    BotonCallBack BGuardar(77.f, 710.f, 200, 50, "Guardar", font, 30, [&]() {
        cout << "Guardando partida..." << endl;
        Guardador::Guardar("savegame.txt", nivelActual, jX, jY, jugador, mochila, *party);
        cout << "¡Partida guardada exitosamente!" << endl;
        });

    BotonCallBack Bdados(1330.f, 450.f, 200, 50, "Girar Dados", font, 30, [&]() {
        if (estadoActual == ESPERANDO_TIRAR && tiradasRestantes > 0) {
            cout << "Iniciando turno..." << endl;
            TirarDados();
            DadoRsprite.setTexture(dadoTextureR[Dado1 - 1]);
            DadoBsprite.setTexture(dadoTextureB[Dado2 - 1]);
            MostrarDados();

            movimientosRestantesDado1 = Dado1;
            movimientosRestantesDado2 = Dado2;
            estadoActual = MOVIENDO_DADO1;
            direccionActualDado1 = '\0';
            direccionActualDado2 = '\0';
            tiradasRestantes--;

            cout << "Tiradas restantes: " << tiradasRestantes << "/" << MAX_TIRADAS_POR_NIVEL << endl;
            cout << "Dado 1 (Rojo): " << Dado1 << " movimientos" << endl;
            cout << "Dado 2 (Azul): " << Dado2 << " movimientos" << endl;
            cout << "Elige dirección para el Dado 1 (WASD)" << endl;
        }
        else if (tiradasRestantes == 0) {
            cout << "¡No tienes más tiradas! Debes avanzar al siguiente nivel o reintentar." << endl;
        }
        });

    Clock relojS;
    int indice = 0;
    float tiempoAnimacion = 0.2f;

    vector<vector<int>> TpjM;
    TpjM = CrearMatriz();
    MatrizPj(TpjM);

    MoverVision(vision, jY, jX, 's');

    Texture BarraTexto;
    if (!BarraTexto.loadFromFile(assets.getTexturePath("BarraT.png"))) {
        cerr << "Error cargando: " << assets.getTexturePath("BarraT.png") << endl;
    }
    Sprite Sbarra;
    Sbarra.setTexture(BarraTexto);
    Sbarra.setPosition(350.f, 750.f);

    sf::RenderWindow window(sf::VideoMode(ventanaW, ventanaH), "Juego de Dados");

    while (window.isOpen()) {

        if (jugador.vida <= 0) {
        

            // Reiniciar nivel y variables
            nivelActual = 1;
            jX = 0;
            jY = 0;
            jugador.vidaTotal = 3;
            jugador.vida = jugador.vidaTotal;
            jugador.ataque = 1;

            // Recrear matrices
            CargarNivel(NivelActivo, nivelActual);
            TpjM = CrearMatriz();
            MatrizPj(TpjM);
            vision = CrearMatriz();
            Rvision(vision);
            MoverVision(vision, jY, jX, 's');
            estadoActual = ESPERANDO_TIRAR;
            tiradasRestantes = MAX_TIRADAS_POR_NIVEL;

            // Guardar automáticamente la partida
            Guardador::Guardar("savegame.txt", nivelActual, jX, jY, jugador, mochila, *party);

            // Breve pausa para no saturar la consola
            sf::sleep(sf::seconds(1.0f));
        }

        if (relojS.getElapsedTime().asSeconds() >= tiempoAnimacion) {
            indice = (indice + 1) % 8;
            relojS.restart();
        }

        Event event;
        while (window.pollEvent(event)) {

            if (enBatalla && sistemaCombate) {
                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Space) {
                    if (!sistemaCombate->CombateTerminado()) {
                        sistemaCombate->Actualizar();
                    }

                    if (sistemaCombate->CombateTerminado()) {
                        delete sistemaCombate;
                        sistemaCombate = nullptr;
                        enBatalla = false;
                    }
                }
            }
            else {
                if (NivelActivo[jY][jX] == -2) {
                    if (nivelActual < TOTAL_NIVELES) {
                        nivelActual++;
                        cout << "¡Felicidades! Avanzando al nivel " << nivelActual << endl;

                        CargarNivel(NivelActivo, nivelActual);
                        jX = 0;
                        jY = 0;
                        TpjM = CrearMatriz();
                        MatrizPj(TpjM);
                        vision = CrearMatriz();
                        Rvision(vision);
                        MoverVision(vision, jY, jX, 's');
                        estadoActual = ESPERANDO_TIRAR;
                        tiradasRestantes = MAX_TIRADAS_POR_NIVEL;
                        imprimirMatriz(NivelActivo);

                        // Asignar skins aleatorias a enemigos del nuevo nivel
                        for (int i = 0; i < 10; i++) {
                            for (int j = 0; j < 10; j++) {
                                if (NivelActivo[i][j] == 4) {
                                    skinsPorPosicion[i][j] = rand() % skinsEnemigos.size();
                                }
                            }
                        }
                    }
                    else {
                        cout << "¡FELICIDADES! Has completado todos los niveles del juego." << endl;
                    }
                }

                Bdados.handleEvent(event, window);
                Binventario.handleEvent(event, window);
                BGuardar.handleEvent(event, window);

                // Manejar eventos de mochila y taberna
                mochila.ManejarEvento(event, window);
                if (taberna.EsVisible()) {
                    taberna.ManejarEvento(event, window);
                }

                if (event.type == Event::KeyPressed) {
                    if (relojMovimiento.getElapsedTime().asSeconds() < DELAY_MOVIMIENTO) {
                        continue;
                    }

                    char teclaPresionada = '\0';

                    if (event.key.code == Keyboard::W) teclaPresionada = 'w';
                    else if (event.key.code == Keyboard::S) teclaPresionada = 's';
                    else if (event.key.code == Keyboard::A) teclaPresionada = 'a';
                    else if (event.key.code == Keyboard::D) teclaPresionada = 'd';

                    if (teclaPresionada != '\0') {
                        if (estadoActual == MOVIENDO_DADO1) {
                            if (direccionActualDado1 == '\0') {
                                if (MovimientoValido(jY, jX, teclaPresionada)) {
                                    direccionActualDado1 = teclaPresionada;
                                    cout << "Dirección Dado 1 establecida: " << direccionActualDado1 << endl;
                                }
                            }

                            if (direccionActualDado1 == teclaPresionada && movimientosRestantesDado1 > 0) {
                                if (IntentarMovimiento(TpjM, vision, jY, jX, direccionActualDado1,
                                    Tpj, TpjA, TpjAb, TpjD, TpjI)) {
                                    movimientosRestantesDado1--;
                                    relojMovimiento.restart();

                                    cout << "Movimientos restantes Dado 1: " << movimientosRestantesDado1 << endl;
                                    imprimirMatriz(NivelActivo);


                                    if (VerificarEnemigo(NivelActivo, vision, jY, jX)) {
                                        enBatalla = true;
                                        sistemaCombate = new SistemaCombate(&jugador, party, &font);



                                        // CRÍTICO: Crear enemigos ANTES de que el constructor llame IniciarCombate
                                        sistemaCombate->cantidadEnemigos = (rand() % 2) + 1; // 1-2 enemigos
                                        for (int i = 0; i < sistemaCombate->cantidadEnemigos; i++) {
                                            sistemaCombate->enemigos[i] = new Enemigo(nivelActual);
                                        }

                                        // Inicializar todos los punteros de enemigos a nullptr
                                        for (int i = sistemaCombate->cantidadEnemigos; i < 3; i++) {
                                            sistemaCombate->enemigos[i] = nullptr;
                                        }
                                        sistemaCombate->ActualizarSprites();
                                    }
                                    else if (VerificarBoss(NivelActivo, vision, jY, jX)) {
                                        enBatalla = true;
                                        sistemaCombate = new SistemaCombate(&jugador, party, &font);

                                        // 👑 Solo 1 enemigo: el Boss
                                        sistemaCombate->cantidadEnemigos = 1;
                                        sistemaCombate->enemigos[0] = new Boss(nivelActual);

                                        // Aseguramos que los demás espacios estén vacíos
                                        for (int i = 1; i < 3; i++) {
                                            sistemaCombate->enemigos[i] = nullptr;
                                        }

                                        // Iniciar combate con fondo negro y sprite del jefe
                                        sistemaCombate->IniciarCombateBoss();
                                    }

                                    if (movimientosRestantesDado1 == 0) {
                                        ProcesarEventosCasilla(NivelActivo, jY, jX, jugador, taberna,
                                            nivelActual, jX, jY, mochila, *party);
                                        estadoActual = MOVIENDO_DADO2;
                                        cout << "Dado 1 completado. Elige dirección para el Dado 2 (WASD)" << endl;
                                    }
                                }
                            }
                        }
                        else if (estadoActual == MOVIENDO_DADO2) {
                            if (direccionActualDado2 == '\0') {
                                if (MovimientoValido(jY, jX, teclaPresionada)) {
                                    direccionActualDado2 = teclaPresionada;
                                    cout << "Dirección Dado 2 establecida: " << direccionActualDado2 << endl;
                                }
                            }

                            if (direccionActualDado2 == teclaPresionada && movimientosRestantesDado2 > 0) {
                                if (IntentarMovimiento(TpjM, vision, jY, jX, direccionActualDado2,
                                    Tpj, TpjA, TpjAb, TpjD, TpjI)) {
                                    movimientosRestantesDado2--;
                                    relojMovimiento.restart();

                                    cout << "Movimientos restantes Dado 2: " << movimientosRestantesDado2 << endl;
                                    imprimirMatriz(NivelActivo);

									MoverVision(vision, jY, jX, direccionActualDado2);

                                    if (VerificarEnemigo(NivelActivo, vision, jY, jX)) {
                                        enBatalla = true;
                                        sistemaCombate = new SistemaCombate(&jugador, party, &font);

                                        // Crear enemigos según nivel
                                        sistemaCombate->cantidadEnemigos = (rand() % 2) + 1;
                                        for (int i = 0; i < sistemaCombate->cantidadEnemigos; i++) {
                                            sistemaCombate->enemigos[i] = new Enemigo(nivelActual);
                                        }

                                        // Inicializar punteros restantes
                                        for (int i = sistemaCombate->cantidadEnemigos; i < 3; i++) {
                                            sistemaCombate->enemigos[i] = nullptr;
                                        }
                                        sistemaCombate->ActualizarSprites();
                                    }
                                    else if (VerificarBoss(NivelActivo, vision, jY, jX)) {
                                        enBatalla = true;
                                        sistemaCombate = new SistemaCombate(&jugador, party, &font);

                                        sistemaCombate->cantidadEnemigos = 1;
                                        sistemaCombate->enemigos[0] = new Boss(nivelActual);
                                        for (int i = 1; i < 3; i++) {
                                            sistemaCombate->enemigos[i] = nullptr;
                                        }
                                    }

                                    if (movimientosRestantesDado2 == 0) {
                                        estadoActual = TURNO_COMPLETADO;
                                        cout << "Turno completado. Procesando eventos de casilla..." << endl;

                                        ProcesarEventosCasilla(NivelActivo, jY, jX, jugador, taberna,
                                            nivelActual, jX, jY, mochila, *party);

                                        cout << "Presiona 'Girar Dados' para siguiente turno." << endl;
                                    }
                                }
                            }
                        }
                    }
                }
            }

            if (event.type == Event::Closed) {
                window.close();
            }
        }

        window.clear();

        // Dibujar según el estado
        if (enBatalla && sistemaCombate) {
            // Modo batalla
            window.draw(spriteHubiz);
            window.draw(spriteHubde);
            window.draw(TextoNivel);
            window.draw(Gold);
            window.draw(Cantidaddepasos);
            window.draw(VidaJugador);
            fondoCombate.drawFirst(window, offsetX, offsetY);
            window.draw(Sbarra);
            sistemaCombate->Dibujar(window);
        }
        else {
            // Modo exploración normal
            grid.drawFirst(window, offsetX, offsetY);
            
            // Calcular la posición real del jugador con offset
            int pjPosX = jX * casillaW + offsetX;
            int pjPosY = jY * casillaH + offsetY;

            // dibujar muros
            window.draw(SmuroIz);

            // Dibujar elementos del nivel
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    if (vision[i][j] == 1) {
                        int Posx = j * casillaW + offsetX;
                        int Posy = i * casillaH + offsetY;

                        switch (NivelActivo[i][j]) {
                        case -1:
                            break;
                        case 1:
                            spriteCofre.setTexture(Tcofre);
                            spriteCofre.setScale(1, 1);
                            spriteCofre.setPosition(Posx + 30, Posy + 32);
                            window.draw(spriteCofre);
                            break;
                        case 2:
                            spriteTaverna.setTexture(Ttaverna);
                            spriteTaverna.setScale(0.2f, 0.2f);
                            spriteTaverna.setPosition(Posx + 10, Posy);
                            window.draw(spriteTaverna);
                            break;
                        case -4:
                            spriteEnemigo.setTexture(Tboss);
                            spriteEnemigo.setScale(2.0f, 2.0f);
                            spriteEnemigo.setPosition(Posx, Posy);
                            window.draw(spriteEnemigo);
                            break;
                        case 4: // Enemigo
                        {
                            int skinIndex = skinsPorPosicion[i][j];
                            if (skinIndex >= 0 && skinIndex < texturaEnemigos.size()) {
                                spriteEnemigo.setTexture(texturaEnemigos[skinIndex]);
                                spriteEnemigo.setScale(1.5f, 1.5f);
                                spriteEnemigo.setPosition(Posx + 30, Posy + 10);
                                window.draw(spriteEnemigo);
                            }
                        }
                        break;

                        case -2:
                            break;
                        case -3:
                            spriteGuardado.setTexture(TguardadoSprite);
                            spriteGuardado.setScale(0.08f, 0.08f);
                            spriteGuardado.setPosition(Posx + 40, Posy + 20);
                            window.draw(spriteGuardado);
                            break;
                        
                        }
                    }
                }
            }

            // Dibujar niebla
            for (int i = 0; i < 10; i++) {
                for (int j = 0; j < 10; j++) {
                    bool dibujar = true;
                    int Posx = j * casillaW + offsetX;
                    int Posy = i * casillaH + offsetY;
                    Svision.setScale(1.8f, 1.8f);
                    Svision.setPosition(Posx, Posy);

                    switch (vision[i][j]) {
                    case 0:
                        Svision.setTexture(Tvision);
                        break;
                    default:
                        dibujar = false;
                        break;
                    }
                    if (dibujar == true) {
                        Svision.setPosition(Posx + 10, Posy + 15);
                        window.draw(Svision);
                    }
                }
            }

            //mostar hub
            window.draw(spriteHubiz);
            window.draw(spriteHubde);

            // Dibujar jugador
            sprite.setTexture(Tpj[indice]);
            sprite.setScale(2, 2);
            sprite.setPosition(pjPosX + 20, pjPosY);
            window.draw(sprite);

            // Dibujar UI
            window.draw(DadoRsprite);
            window.draw(DadoBsprite);

            // Mostrar movimientos restantes según fase
            string textoMovimientos = "";
            if (estadoActual == MOVIENDO_DADO1) {
                textoMovimientos = "D1: " + to_string(movimientosRestantesDado1);

            }
            else if (estadoActual == MOVIENDO_DADO2) {
                textoMovimientos = "D2: " + to_string(movimientosRestantesDado2);

            }
            else if (estadoActual == TURNO_COMPLETADO) {
                textoMovimientos = "0";
                // Reiniciar estado para el próximo turno
                estadoActual = ESPERANDO_TIRAR;
            }

            Cantidaddepasos.setString(textoMovimientos);
            window.draw(Cantidaddepasos);
            window.draw(TextoFase);

            // Dibujar mochila y taberna
            mochila.Dibujar(window);
            taberna.Dibujar(window);

            // Mostrar nivel actual
            TextoNivel.setString("Nivel: " + to_string(nivelActual) + "/" + to_string(TOTAL_NIVELES));
            window.draw(TextoNivel);

            // Mostrar tiradas restantes
            TextoTiradas.setString("Tiradas: " + to_string(tiradasRestantes) + "/" + to_string(MAX_TIRADAS_POR_NIVEL));
            if (tiradasRestantes <= 3) {
                TextoTiradas.setFillColor(Color::Red);
            }
            else {
                TextoTiradas.setFillColor(Color::White);
            }
            window.draw(TextoTiradas);

            // Mostrar vida del jugador
            VidaJugador.setString("Vida: " + to_string(jugador.vida) + "/" + to_string(jugador.vidaTotal));
            window.draw(VidaJugador);

            // Mostrar oro actual
            int oro = 20;
            Gold.setString(to_string(oro));
            if (oro < 10) {
                Gold.setPosition(162.f, 100.f);
            }
            else if (oro > 10) {
                Gold.setPosition(152.f, 100.f);
            }
            else if (oro <= 100) {
                Gold.setPosition(140.f, 100.f);
            }

            window.draw(Gold);

            // Mostrar botones
            Binventario.draw(window);
            

            // Solo mostrar botón de dados cuando se puede usar
            if (estadoActual == ESPERANDO_TIRAR && tiradasRestantes > 0) {
                Bdados.draw(window);
            }
        }

        window.display();
    }

    // ============================================
    // LIMPIEZA AL FINALIZAR
    // ============================================
    if (sistemaCombate) delete sistemaCombate;
    if (enemigoActual) delete enemigoActual;
    delete party;

    return 0;
}