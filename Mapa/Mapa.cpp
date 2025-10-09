#include <SFML/Graphics.hpp>
#include "paths.h"
#include "Matriz.h"
#include "Fondos.h"
#include "Dados.h"
#include "Botones.h"
#include "Cofre.h"
#include "Mochila.h"
#include "Enemigo.h"

using namespace std;
using namespace sf;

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

int main() {
    AssetManager assets("assets");

	// Mochila del jugador
	Mochila mochila(10);
	


    // Cargar fuente
    Font font;
    string fontPath = assets.getFontPath("Minecraft.ttf");
    cout << "Intentando cargar fuente desde: " << fontPath << endl;
    cout << "Archivo existe: " << (fs::exists(fontPath) ? "SÍ" : "NO") << endl;

    if (!font.loadFromFile(fontPath)) {
        cerr << "✗ Error: No se pudo cargar la fuente desde: " << fontPath << endl;
        cerr << "Intentando con fuente del sistema..." << endl;

        // Intentar con fuentes del sistema Windows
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
            cerr << "✗ No se pudo cargar ninguna fuente. El programa necesita Minecraft.ttf" << endl;
            cerr << "Soluciones:" << endl;
            cerr << "1. Coloca Minecraft.ttf en: " << fontPath << endl;
            cerr << "2. O descargalo desde: https://www.curseforge.com/minecraft/mods" << endl;
            return -1;
        }
    }
    else {
        cout << "✓ Fuente cargada correctamente desde: " << fontPath << endl;
    }

    // Variables de nivel
    int nivelActual = 1;
    const int TOTAL_NIVELES = 5;

    // Cofres
	Cofre cofre(&mochila, nivelActual);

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

    // Calcular offset para centrar el grid
    int offsetX = (ventanaW - gridW) / 2;
    int offsetY = (ventanaH - gridH) / 2;

    //grid 10x10
    int casillaW = 90;
    int casillaH = 90;
    Background grid;
    if (!grid.loadFromFile(assets.getTexturePath("grid.png"), Vector2u(900, 900))) {
        cerr << "Error cargando grid" << endl;
    }

    // Texturas de casillas
    Texture Tcofre, Ttaverna, Tenemigo, Tposicionfinal, Tguardado;

    Texture TpjA[9];
    Texture TpjAb[9];
    Texture TpjD[9];
    Texture TpjI[9];
    Texture Tpj[9];

	// Cargar Texturas taverna
   if (!Ttaverna.loadFromFile(assets.getTexturePath("Taverna.png"))) {
        cerr << "Error cargando taverna.png" << endl;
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

    // Cargar texturas de dados rojos
    for (int i = 0; i < 6; i++) {
        string num = to_string(i + 1);
        if (!dadoTextureR[i].loadFromFile(assets.getTexturePath("Dados" + num + ".png"))) {
            cerr << "Error cargando Dados" << num << ".png" << endl;
        }
    }

    // Cargar texturas de dados azules
    for (int i = 0; i < 6; i++) {
        string num = to_string(i + 1);
        if (!dadoTextureB[i].loadFromFile(assets.getTexturePath("DadosB" + num + ".png"))) {
            cerr << "Error cargando DadosB" << num << ".png" << endl;
        }
    }

    //posicionar dados y escalarlos
    DadoRsprite.setScale(0.5f, 0.5f);
    DadoBsprite.setScale(0.5f, 0.5f);
    DadoRsprite.setPosition(1350.f, 700.f);
    DadoBsprite.setPosition(1450.f, 700.f);

	//Texto pasos
    Text Cantidaddepasos;
    Cantidaddepasos.setFont(font);
    Cantidaddepasos.setCharacterSize(24);
    Cantidaddepasos.setFillColor(Color::White);
    Cantidaddepasos.setPosition(1330.f, 650.f);

	
    

    // Texto para mostrar nivel actual
    Text TextoNivel;
    TextoNivel.setFont(font);
    TextoNivel.setCharacterSize(30);
    TextoNivel.setFillColor(Color::Red);
    TextoNivel.setPosition(1350.f, 100.f);

    // Texto para mostrar el oro actual
    Text Gold;
    Gold.setFont(font);
    Gold.setCharacterSize(30);
    Gold.setFillColor(Color::Yellow);
    Gold.setPosition(100.f, 100.f);
    // Botones del inventario y stats
    BotonCallBack Binventario(50.f, 800.f, 200, 50, "Inventario", font, 30, [&]() {
        cout << "\n--- INVENTARIO ---" << endl;
        mochila.MostrarArmas();
		jugador.imprimirEstado();
		});

    // Botones de dados
    BotonCallBack Bdados(1350.f, 820.f, 200, 50, "Girar Dados", font, 30, [&]() {
        cout << "Iniciando juego..." << endl;
        TirarDados();
        DadoRsprite.setTexture(dadoTextureR[Dado1 - 1]);
        DadoBsprite.setTexture(dadoTextureB[Dado2 - 1]);
        MostrarDados();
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

    sf::RenderWindow window(sf::VideoMode(ventanaW, ventanaH), "SFML works!");
    sf::CircleShape shape(100.f);
    shape.setFillColor(sf::Color::Green);

    while (window.isOpen()) {

        if (relojS.getElapsedTime().asSeconds() >= tiempoAnimacion) {
            indice = (indice + 1) % 8;
            relojS.restart();
        }

        Event movimento;
        Event event;
        while (window.pollEvent(event)) {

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
                    suma = 0;
                    imprimirMatriz(NivelActivo);
                }
                else {
                    cout << "¡FELICIDADES! Has completado todos los niveles del juego." << endl;
                }
            }

            // Validaciones opcionales cuando suma == 0
            if (suma == 0) {
                int resultado = validacionNo(NivelActivo, jY, jX);
                if (resultado == 1) {
                    NivelActivo[jY][jX] = 0;
					cofre.AbrirCofre();
                    cout << "¡Has abierto un cofre y encontrado tesoro!" << endl;
                }
                else if (resultado == 2) {
                    cout << "¡Bienvenido a la taberna! Descansa y recupera fuerzas." << endl;
                    NivelActivo[jY][jX] = 0;
                }
                else if (resultado == 4) {
                    NivelActivo[jY][jX] = 0;
                    cout << "Progreso guardado. Puedes continuar tu aventura más tarde." << endl;
                }
            }
			// Manejo de eventos del botón de dados
            Bdados.handleEvent(event, window);
			Binventario.handleEvent(event, window);

            if (event.type == Event::KeyPressed) {
                if (event.key.code == Keyboard::W) {
                    if (jY > 0 && suma != 0) {
                        suma--;
                        int tempY = jY - 1;
                        validacionOb(NivelActivo, tempY, jX);
                        movimientojugador(TpjM, jY, jX, 'w');
                        MoverVision(vision, jY, jX, 'w');
                        cout << "Arriba" << endl;
                        imprimirMatriz(NivelActivo);
                        imprimirMatriz(TpjM);
                        std::copy(std::begin(TpjA), std::end(TpjA), std::begin(Tpj));
                    }
                }
                if (event.key.code == Keyboard::S) {
                    if (jY < 9 && suma != 0) {
                        suma--;
                        int tempY = jY + 1;
                        validacionOb(NivelActivo, tempY, jX);
                        movimientojugador(TpjM, jY, jX, 's');
                        MoverVision(vision, jY, jX, 's');
                        cout << "Abajo" << endl;
                        imprimirMatriz(NivelActivo);
                        imprimirMatriz(TpjM);
                        std::copy(std::begin(TpjAb), std::end(TpjAb), std::begin(Tpj));
                    }
                }
                if (event.key.code == Keyboard::D) {
                    if (jX < 9 && suma != 0) {
                        suma--;
                        int tempX = jX + 1;
                        validacionOb(NivelActivo, jY, tempX);
                        movimientojugador(TpjM, jY, jX, 'd');
                        MoverVision(vision, jY, jX, 'd');
                        cout << "Derecha" << endl;
                        imprimirMatriz(NivelActivo);
                        imprimirMatriz(TpjM);
                        std::copy(std::begin(TpjD), std::end(TpjD), std::begin(Tpj));
                    }
                }
                if (event.key.code == Keyboard::A) {
                    if (jX > 0 && suma != 0) {
                        suma--;
                        int tempX = jX - 1;
                        validacionOb(NivelActivo, jY, tempX);
                        movimientojugador(TpjM, jY, jX, 'a');
                        MoverVision(vision, jY, jX, 'a');
                        cout << "Izquierda" << endl;
                        imprimirMatriz(NivelActivo);
                        imprimirMatriz(TpjM);
                        std::copy(std::begin(TpjI), std::end(TpjI), std::begin(Tpj));
                    }
                }
            }

            if (event.type == Event::Closed) {
                window.close();
            }
        }

        window.clear();
        grid.drawFirst(window, offsetX, offsetY);

        // Calcular la posición real del jugador con offset
        int pjPosX = jX * casillaW + offsetX;
        int pjPosY = jY * casillaH + offsetY;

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
                        spriteCofre.setPosition(Posx + 25, Posy + 32);
                        window.draw(spriteCofre);
                        break;
                    case 2:
                        spriteTaverna.setTexture(Ttaverna);
                        spriteTaverna.setScale(0.2f, 0.2f);
                        spriteTaverna.setPosition(Posx + 10, Posy );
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

        // Dibujar jugador
        sprite.setTexture(Tpj[indice]);
        sprite.setScale(2, 2);
        sprite.setPosition(pjPosX + 20, pjPosY);
        window.draw(sprite);

        // Dibujar UI
        window.draw(DadoRsprite);
        window.draw(DadoBsprite);
        Cantidaddepasos.setString("Pasos restantes: " + to_string(suma));
        window.draw(Cantidaddepasos);

        // Mostrar nivel actual
        TextoNivel.setString("Nivel: " + to_string(nivelActual) + "/" + to_string(TOTAL_NIVELES));
        window.draw(TextoNivel);

        // Mostrar oro actual
        int oro = 0;
        Gold.setString("Oro: " + to_string(oro));
        window.draw(Gold);

		//Mostrar boton inventario
		Binventario.draw(window);


        if (suma == 0) {
            Bdados.draw(window);
        }

        window.display();
    }
    return 0;
}