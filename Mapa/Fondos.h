#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

using namespace std;
using namespace sf;

class Background {
private:
    vector<Texture> textures;
    vector<string> imageFiles;
    Sprite sprite;
    RectangleShape fallbackShape;
    bool usingFallback;
    int currentBgIndex;
    Vector2u windowSize;

    // Variables para animación automática
    float animationTimer;
    float animationSpeed; // segundos entre cambios
    bool autoAnimation;

    void createFallback(const Vector2u& winSize) {
        fallbackShape.setSize(Vector2f(winSize.x, winSize.y));
        fallbackShape.setFillColor(Color(30, 30, 30));
        fallbackShape.setPosition(0, 0);
        usingFallback = true;
    }

    void scaleToWindow() {
        if (!usingFallback && !textures.empty()) {
            Vector2u textureSize = textures[currentBgIndex].getSize();
            float scaleX = static_cast<float>(windowSize.x) / textureSize.x;
            float scaleY = static_cast<float>(windowSize.y) / textureSize.y;
            sprite.setScale(scaleX, scaleY);
        }
    }

public:
    Background() : usingFallback(false), currentBgIndex(0), animationTimer(0.0f), animationSpeed(2.0f), autoAnimation(false) {}

    // Añadir una imagen a la lista de fondos
    bool addBackground(const string& filename) {
        Texture tempTexture;
        cout << "Intentando cargar: " << filename << "... ";
        if (tempTexture.loadFromFile(filename)) {
            textures.push_back(tempTexture);
            imageFiles.push_back(filename);
            cout << "OK" << endl;
            return true;
        }
        else {
            cout << "FALLO" << endl;
            return false;
        }
    }

    // Cargar un fondo específico
    bool loadFromFile(const string& filename, const Vector2u& winSize) {
        windowSize = winSize;

        // Limpiar fondos anteriores
        textures.clear();
        imageFiles.clear();
        currentBgIndex = 0;

        if (addBackground(filename)) {
            sprite.setTexture(textures[0]);
            scaleToWindow();
            usingFallback = false;
            return true;
        }
        else {
            createFallback(winSize);
            return false;
        }
    }

    // Cargar múltiples fondos
    void loadMultipleBackgrounds(const vector<string>& filenames, const Vector2u& winSize) {
        windowSize = winSize;
        textures.clear();
        imageFiles.clear();

        for (const string& filename : filenames) {
            addBackground(filename);
        }

        if (!textures.empty()) {
            currentBgIndex = 0;
            sprite.setTexture(textures[0]);
            scaleToWindow();
            usingFallback = false;
        }
        else {
            createFallback(winSize);
        }
    }

    // Cambiar al siguiente fondo
    void nextBackground() {
        if (!textures.empty()) {
            currentBgIndex = (currentBgIndex + 1) % textures.size();
            sprite.setTexture(textures[currentBgIndex]);
            scaleToWindow();
            usingFallback = false;
        }
    }

    // Cambiar al fondo anterior
    void previousBackground() {
        if (!textures.empty()) {
            currentBgIndex--;
            if (currentBgIndex < 0) {
                currentBgIndex = textures.size() - 1;
            }
            sprite.setTexture(textures[currentBgIndex]);
            scaleToWindow();
            usingFallback = false;
        }
    }

    // Cambiar a un fondo específico por índice
    bool setBackground(int index) {
        if (index >= 0 && index < textures.size()) {
            currentBgIndex = index;
            sprite.setTexture(textures[currentBgIndex]);
            scaleToWindow();
            usingFallback = false;
            return true;
        }
        return false;
    }

    // Configurar animación automática
    void setAutoAnimation(bool enabled, float speedSeconds = 2.0f) {
        autoAnimation = enabled;
        animationSpeed = speedSeconds;
        animationTimer = 0.0f;
    }

    // Actualizar animación (llamar en cada frame)
    void update(float deltaTime) {
        if (autoAnimation && textures.size() > 1) {
            animationTimer += deltaTime;
            if (animationTimer >= animationSpeed) {
                nextBackground();
                animationTimer = 0.0f;
            }
        }
    }


    // Obtener información
    bool isUsingFallback() const {
        return usingFallback;
    }

    int getCurrentBackgroundIndex() const {
        return currentBgIndex;
    }

    int getTotalBackgrounds() const {
        return textures.size();
    }

    string getCurrentBackgroundName() const {
        if (usingFallback || imageFiles.empty()) {
            return "Fallback";
        }
        return imageFiles[currentBgIndex];
    }

    bool isAnimationActive() const {
        return autoAnimation;
    }

    float getAnimationSpeed() const {
        return animationSpeed;
    }

    void drawFirst(RenderWindow& window, int offsetX, int offsetY) {
        sprite.setPosition(offsetX, offsetY);
        window.draw(sprite);
    }
};