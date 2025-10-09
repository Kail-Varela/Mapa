#include <SFML/Graphics.hpp>
#include <functional>
#include <string>

using namespace sf;
using namespace std;


class BotonCallBack {
private:
    RectangleShape shape;
    Text text;
    function<void()> onClick;

public:
    BotonCallBack(float x, float y, float width, float height,
        string btnText, Font& font, int Fsize,
        function<void()> callback)
        :onClick(callback) {

        shape.setPosition(x, y);
        shape.setSize(Vector2f(width, height));
        shape.setFillColor(Color(100, 100, 100));
        shape.setOutlineThickness(3);
        shape.setOutlineColor(Color::White);
        text.setFont(font);
        text.setString(btnText);
        text.setCharacterSize(Fsize);
        text.setFillColor(Color::White);

        // Centrar texto
        FloatRect textBounds = text.getLocalBounds();
        text.setOrigin(textBounds.left + textBounds.width / 2.0f,
            textBounds.top + textBounds.height / 2.0f);
        text.setPosition(x + width / 2, y + height / 2);
    }

    void handleEvent(const Event& event, const RenderWindow& window) {
        if (event.type == Event::MouseButtonPressed) {
            if (event.mouseButton.button == Mouse::Left) {
                Vector2f mousePos = window.mapPixelToCoords(
                    Vector2i(event.mouseButton.x, event.mouseButton.y));

                if (shape.getGlobalBounds().contains(mousePos)) {
                    onClick(); // Ejecutar callback
                }
            }
        }
    }

    void draw(RenderTarget& target) {
        target.draw(shape);
        target.draw(text);
    }
};