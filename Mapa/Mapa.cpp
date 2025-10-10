#include <SFML/Graphics.hpp>
#include "paths.h"
#include "Matriz.h"
#include "Fondos.h"
#include "Cofre.h"
#include "Combate.h"

using namespace std;
using namespace sf;

// Variables globales para el sistema de dados
enum EstadoDado {
    ESPERANDO_TIRAR,      // Esperando que el jugador tire los dados
    MOVIENDO_DADO1,       // Moviendo con el primer dado
    MOVIENDO_DADO2,       // Moviendo con el segundo dado
    TURNO_COMPLETADO      // Turno completado
};

EstadoDado estadoActual = ESPERANDO_TIRAR;
int movimientosRestantesDado1 = 0;
int movimientosRestantesDado2 = 0;
char direccionActualDado1 = '\0';  // Dirección elegida para dado 1
char direccionActualDado2 = '\0';  // Dirección elegida para dado 2

// Variables para límite de tiradas
const int MAX_TIRADAS_POR_NIVEL = 10;
int tiradasRestantes = MAX_TIRADAS_POR_NIVEL;

// Variables para controlar velocidad de movimiento
Clock relojMovimiento;
const float DELAY_MOVIMIENTO = 0.3f; // 300ms entre movimientos

// Función para cargar nivel según el número
void CargarNivel(vector<vector<int>>& nivel, int numeroNivel) {
    nivel = CrearMatriz();
    switch (numeroNivel) {
    case 1:
        LlenarMatrizLP(nivel);
        break;
    case 2:
        LlenarMatrizLP(nivel);
        break;
    case 3:
        LlenarMatrizLP(nivel);
        break;
    case 4:
        LlenarMatrizLP(nivel);
        break;
    case 5:
        LlenarMatrizLP(nivel);
        break;
    }
}

// Función para validar si el movimiento es posible
bool MovimientoValido(int jY, int jX, char direccion) {
    switch(direccion) {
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
    
    // Actualizar la animación según la dirección
    switch(direccion) {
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
bool VerificarEnemigo(vector<vector<int>>& NivelActivo, int jY, int jX) {
    if (NivelActivo[jY][jX] == -3) {  // -3 es enemigo según tu código original
        NivelActivo[jY][jX] = 0;
        return true;
    }
    return false;
}

// Función para procesar eventos al final del movimiento completo
void ProcesarEventosCasilla(vector<vector<int>>& NivelActivo, int jY, int jX, 
                            Cofre& cofre, Jugador& jugador) {
    int resultado = validacionNo(NivelActivo, jY, jX);
    if (resultado == 1) {
        NivelActivo[jY][jX] = 0;
        cofre.AbrirCofre();
        cout << "¡Has abierto un cofre y encontrado tesoro!" << endl;
    }
    else if (resultado == 2) {
        cout << "¡Bienvenido a la taberna! Descansa y recupera fuerzas." << endl;
        NivelActivo[jY][jX] = 0;
        // Aquí podrías agregar lógica de recuperación de vida
        jugador.vida = jugador.vidaTotal;
        cout << "¡Vida restaurada completamente!" << endl;
    }
    else if (resultado == 4) {
        NivelActivo[jY][jX] = 0;
        cout << "Progreso guardado. Puedes continuar tu aventura más tarde." << endl;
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

    // Intentar movimiento en la dirección actual
    if (MovimientoValido(jY, jX, direccionActual)) {
        RealizarMovimiento(TpjM, vision, jY, jX, direccionActual,
            Tpj, TpjA, TpjAb, TpjD, TpjI);
        return true;
    }

    // Si no es válido, intentar dirección opuesta
    char direccionOpuesta = ObtenerDireccionOpuesta(direccionActual);
    if (direccionOpuesta != '\0' && MovimientoValido(jY, jX, direccionOpuesta)) {
        cout << "¡Golpeaste una pared! Rebotando en dirección opuesta: " << direccionOpuesta << endl;
        direccionActual = direccionOpuesta;
        RealizarMovimiento(TpjM, vision, jY, jX, direccionOpuesta,
            Tpj, TpjA, TpjAb, TpjD, TpjI);
        return true;
    }

    // Si no se puede mover en ninguna dirección
    cout << "¡No hay espacio para rebote! Movimiento bloqueado." << endl;
    return false;
}

//jugador
Jugador jugador;

int main() {

    AssetManager assets("assets");

    // Cargar fuente
    Font font;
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

    // Mochila del jugador
    Mochila mochila(10, &font);
    mochila.CentrarEnPantalla(1600, 900);
	// Agregar armas iniciales a la mochila
	mochila.AgregarArma(Arma("Libro de hechizos para principiantes ",3,1));
   

    // Variables de nivel
    int nivelActual = 1;
    const int TOTAL_NIVELES = 5;

    // Sistema de combate
    bool enBatalla = false;
    SistemaCombate* sistemaCombate = nullptr;
    Enemigo* enemigoActual = nullptr;

    // Cofres
    Cofre cofre(&mochila, nivelActual, &jugador);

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

    // Calcular offset para centrar el grid
    int offsetX = (ventanaW - gridW) / 2;
    int offsetY = (ventanaH - gridH) / 2;

    //grid 10x10
    int casillaW = 90;
    int casillaH = 90;

    //fondos
    Background grid;
    if (!grid.loadFromFile(assets.getTexturePath("grid.png"), Vector2u(900, 900))) {
        cerr << "Error cargando grid" << endl;
    }
    Background fondoCombate;
    if (!fondoCombate.loadFromFile(assets.getTexturePath("FC.png"), Vector2u(900, 900))) {
        cerr << "Error cargando fondo de combate" << endl;
    }

    // Texturas de casillas
    Texture Tcofre, Ttaverna, Tenemigo, Tposicionfinal, Tguardado;

    // Texturas de enemigos
    Texture TenemigoSprites[4];

    Texture TpjA[9];
    Texture TpjAb[9];
    Texture TpjD[9];
    Texture TpjI[9];
    Texture Tpj[9];

    // Cargar Texturas taverna
    if (!Ttaverna.loadFromFile(assets.getTexturePath("Taverna.png"))) {
        cerr << "Error cargando taverna.png" << endl;
    }

    // Cargar texturas de enemigos
    string nombresEnemigos[4] = { "Enemigo1.png", "Enemigo2.png", "Enemigo3.png", "Enemigo4.png" };
    for (int i = 0; i < 4; i++) {
        string pathEnemigo = assets.getTexturePath(nombresEnemigos[i]);
        if (!TenemigoSprites[i].loadFromFile(pathEnemigo)) {
            cerr << "Error cargando: " << pathEnemigo << endl;
        }
        else {
            cout << "✓ Cargado: " << nombresEnemigos[i] << endl;
        }
    }

    // Cargar texturas del personaje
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

    // sprites de casillas
    Sprite sprite;
    Sprite spriteTaverna;

    //Dados
    Texture dadoTextureR[6];
    Texture dadoTextureB[6];
    Sprite DadoRsprite;
    Sprite DadoBsprite;

    //Muros
    Texture Tmuro;
    if (!Tmuro.loadFromFile(assets.getTexturePath("Muro.png"))) {
        cerr << "Error cargando: " << assets.getTexturePath("Muro.png") << endl;
    }
    Sprite SmuroIz;
    SmuroIz.setTexture(Tmuro);
    SmuroIz.setPosition(335.f, 0.f);

    // Cargar texturas de dados rojos
    for (int i = 0; i < 6; i++) {
        string num = to_string(i + 1);
        string pathDado = assets.getTexturePath("Dados" + num + ".png");
        if (!dadoTextureR[i].loadFromFile(pathDado)) {
            cerr << "Error cargando: " << pathDado << endl;
        }
        else {
            cout << "✓ Cargado: Dados" << num << ".png" << endl;
        }
    }

    // Cargar texturas de dados azules
    for (int i = 0; i < 6; i++) {
        string num = to_string(i + 1);
        string pathDado = assets.getTexturePath("DadosB" + num + ".png");
        if (!dadoTextureB[i].loadFromFile(pathDado)) {
            cerr << "Error cargando: " << pathDado << endl;
        }
        else {
            cout << "✓ Cargado: DadosB" << num << ".png" << endl;
        }
    }

    //posicionar dados y escalarlos
    DadoRsprite.setScale(0.5f, 0.5f);
    DadoBsprite.setScale(0.5f, 0.5f);
    DadoRsprite.setPosition(1330.f, 700.f);
    DadoBsprite.setPosition(1430.f, 700.f);

    //Texto pasos
    Text Cantidaddepasos;
    Cantidaddepasos.setFont(font);
    Cantidaddepasos.setCharacterSize(30);
    Cantidaddepasos.setFillColor(Color::White);
    Cantidaddepasos.setPosition(1470.f, 547.f);

    // Texto para mostrar nivel actual
    Text TextoNivel;
    TextoNivel.setFont(font);
    TextoNivel.setCharacterSize(40);
    TextoNivel.setFillColor(Color::White);
    TextoNivel.setPosition(1330.f, 110.f);

    // Texto para mostrar el oro actual
    Text Gold;
    Gold.setFont(font);
    Gold.setCharacterSize(50);
    Gold.setFillColor(Color::Black);

    // Texto para mostrar la vida del jugador
    Text VidaJugador;
    VidaJugador.setFont(font);
    VidaJugador.setCharacterSize(35);
    VidaJugador.setFillColor(Color::White);
    VidaJugador.setPosition(68.f, 740.f);

    // Texto para indicar fase actual
    Text TextoFase;
    TextoFase.setFont(font);
    TextoFase.setCharacterSize(25);
    TextoFase.setFillColor(Color::Yellow);
    TextoFase.setPosition(1330.f, 550.f);

    // Texto para mostrar tiradas restantes
    Text TextoTiradas;
    TextoTiradas.setFont(font);
    TextoTiradas.setCharacterSize(30);
    TextoTiradas.setFillColor(Color::White);
    TextoTiradas.setPosition(1330.f, 280.f);

    // Botones del inventario
    BotonCallBack Binventario(77.f, 650.f, 200, 50, "Inventario", font, 30, [&]() {
        if (mochila.EsVisible()) {
            mochila.Ocultar();
        }
        else {
            mochila.Mostrar();
            mochila.MostrarArmas();
            jugador.imprimirEstado();
        }
    });

    // Botones de dados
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

    //skin del jugador
    Clock relojS;
    int indice = 0;
    float tiempoAnimacion = 0.2f;

    //Matriz del jugador
    vector<vector<int>> TpjM;
    TpjM = CrearMatriz();
    MatrizPj(TpjM);

    // posicion del jugador
    int jX = 0;
    int jY = 0;

    // Inicializar la visión en la posición inicial
    MoverVision(vision, jY, jX, 's');

    //Barra de texto
    Texture BarraTexto;
    if (!BarraTexto.loadFromFile(assets.getTexturePath("BarraT.png"))) {
        cerr << "Error cargando: " << assets.getTexturePath("BarraT.png") << endl;
    }
    Sprite Sbarra;
    Sbarra.setTexture(BarraTexto);
    Sbarra.setPosition(350.f, 750.f);

    sf::RenderWindow window(sf::VideoMode(ventanaW, ventanaH), "Juego de Dados");

    while (window.isOpen()) {

        if (relojS.getElapsedTime().asSeconds() >= tiempoAnimacion) {
            indice = (indice + 1) % 8;
            relojS.restart();
        }

        Event event;
        while (window.pollEvent(event)) {

            // Si estamos en batalla, manejar eventos de combate
            if (enBatalla && sistemaCombate) {
                sistemaCombate->ManejarEvento(event, window);

                if (event.type == Event::KeyPressed && event.key.code == Keyboard::Space) {
                    if (sistemaCombate->CombateTerminado()) {
                        delete sistemaCombate;
                        sistemaCombate = nullptr;
                        delete enemigoActual;
                        enemigoActual = nullptr;
                        enBatalla = false;
                    }
                }
            }
            else {
                // Verificar si llegó a -2 (posición final)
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
                        tiradasRestantes = MAX_TIRADAS_POR_NIVEL; // Resetear tiradas para nuevo nivel
                        imprimirMatriz(NivelActivo);
                    }
                    else {
                        cout << "¡FELICIDADES! Has completado todos los niveles del juego." << endl;
                    }
                }

                // Manejo de eventos de botones
                Bdados.handleEvent(event, window);
                Binventario.handleEvent(event, window);

                // NUEVO SISTEMA DE MOVIMIENTO POR DADOS CON LIMITADOR DE VELOCIDAD
                if (event.type == Event::KeyPressed) {
                    // Verificar que haya pasado suficiente tiempo desde el último movimiento
                    if (relojMovimiento.getElapsedTime().asSeconds() < DELAY_MOVIMIENTO) {
                        continue; // Ignorar el input si es muy rápido
                    }

                    char teclaPresionada = '\0';
                    
                    if (event.key.code == Keyboard::W) teclaPresionada = 'w';
                    else if (event.key.code == Keyboard::S) teclaPresionada = 's';
                    else if (event.key.code == Keyboard::A) teclaPresionada = 'a';
                    else if (event.key.code == Keyboard::D) teclaPresionada = 'd';

                    if (teclaPresionada != '\0') {
                        // FASE 1: Moviendo con el Dado 1
                        if (estadoActual == MOVIENDO_DADO1) {
                            // Primera vez que se presiona una tecla, establecer dirección
                            if (direccionActualDado1 == '\0') {
                                if (MovimientoValido(jY, jX, teclaPresionada)) {
                                    direccionActualDado1 = teclaPresionada;
                                    cout << "Dirección Dado 1 establecida: " << direccionActualDado1 << endl;
                                }   
                            }
                            
                            // Si la dirección está establecida y coincide con la tecla presionada
                            if (direccionActualDado1 == teclaPresionada && movimientosRestantesDado1 > 0) {
                                if (IntentarMovimiento(TpjM, vision, jY, jX, direccionActualDado1,
                                    Tpj, TpjA, TpjAb, TpjD, TpjI)) {
                                    movimientosRestantesDado1--;
                                    relojMovimiento.restart(); // Resetear el temporizador después del movimiento
                                
                                    cout << "Movimientos restantes Dado 1: " << movimientosRestantesDado1 << endl;
                                    imprimirMatriz(NivelActivo);
                                    
                                    // Verificar enemigo
                                    if (VerificarEnemigo(NivelActivo, jY, jX)) {
                                        enBatalla = true;
                                        enemigoActual = new Enemigo(nivelActual);
                                        sistemaCombate = new SistemaCombate(&jugador, enemigoActual, &font, 
                                                                           dadoTextureR, dadoTextureB, TenemigoSprites);
                                    }
                                    
                                    // Si terminamos dado 1, pasar a dado 2
                                    if (movimientosRestantesDado1 == 0) {
                                        estadoActual = MOVIENDO_DADO2;
                                        cout << "Dado 1 completado. Elige dirección para el Dado 2 (WASD)" << endl;
                                    }
                                }
                            }
                        }
                        // FASE 2: Moviendo con el Dado 2
                        else if (estadoActual == MOVIENDO_DADO2) {
                            // Primera vez que se presiona una tecla, establecer dirección
                            if (direccionActualDado2 == '\0') {
                                if (MovimientoValido(jY, jX, teclaPresionada)) {
                                    direccionActualDado2 = teclaPresionada;
                                    cout << "Dirección Dado 2 establecida: " << direccionActualDado2 << endl;
                                }
                            }
                            
                            // Si la dirección está establecida y coincide con la tecla presionada
                            if (direccionActualDado2 == teclaPresionada && movimientosRestantesDado2 > 0) {
                                if (IntentarMovimiento(TpjM, vision, jY, jX, direccionActualDado2,
                                    Tpj, TpjA, TpjAb, TpjD, TpjI)) {
                                    movimientosRestantesDado2--;
                                    relojMovimiento.restart(); // Resetear el temporizador después del movimiento
                                
                                    cout << "Movimientos restantes Dado 2: " << movimientosRestantesDado2 << endl;
                                    imprimirMatriz(NivelActivo);
                                    
                                    // Verificar enemigo
                                    if (VerificarEnemigo(NivelActivo, jY, jX)) {
                                        enBatalla = true;
                                        enemigoActual = new Enemigo(nivelActual);
                                        sistemaCombate = new SistemaCombate(&jugador, enemigoActual, &font, 
                                                                           dadoTextureR, dadoTextureB, TenemigoSprites);
                                    }
                                    
                                    // Si terminamos dado 2, turno completado
                                    if (movimientosRestantesDado2 == 0) {
                                        estadoActual = TURNO_COMPLETADO;
                                        cout << "Turno completado. Procesando eventos de casilla..." << endl;
                                        
                                        // PROCESAR EVENTOS SOLO AL FINAL DEL MOVIMIENTO COMPLETO
                                        ProcesarEventosCasilla(NivelActivo, jY, jX, cofre, jugador);
                                        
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
            sistemaCombate->Actualizar();
            sistemaCombate->Dibujar(window);
        }
        else {
            // Modo exploración normal
            grid.drawFirst(window, offsetX, offsetY);
            mochila.ManejarEvento(event, window);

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
                        case 4:
                            break;
                        case -2:
                            break;
                        case -3:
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
                    Svision.setScale(1.9f, 1.9f);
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
                
            } else if (estadoActual == MOVIENDO_DADO2) {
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
            
            mochila.Dibujar(window);

            // Mostrar nivel actual
            TextoNivel.setString("Nivel: " + to_string(nivelActual) + "/" + to_string(TOTAL_NIVELES));
            window.draw(TextoNivel);

            // Mostrar tiradas restantes
            TextoTiradas.setString("Tiradas: " + to_string(tiradasRestantes) + "/" + to_string(MAX_TIRADAS_POR_NIVEL));
            if (tiradasRestantes <= 3) {
                TextoTiradas.setFillColor(Color::Red); // Advertencia cuando quedan pocas
            } else {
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

            //Mostrar boton inventario
            Binventario.draw(window);

            // Solo mostrar botón de dados cuando se puede usar
            if (estadoActual == ESPERANDO_TIRAR && tiradasRestantes > 0) {
                Bdados.draw(window);
            }
        }

        window.display();
    }

    // Limpieza
    if (sistemaCombate) delete sistemaCombate;
    if (enemigoActual) delete enemigoActual;

    return 0;
}