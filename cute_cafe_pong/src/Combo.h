#pragma once

#include <SFML/Graphics.hpp>
#include <string>

class Combo {
public:
    Combo();

    void reset();
    void increment();

    int getCount() const { return count; }
    std::string getText() const;

    const sf::Text& getTextObject() const { return text; }
    const sf::Sprite& getIconSprite() const { return icon; }

private:
    void updateDisplay();
    bool loadFont();
    bool loadIcon();

    int count = 0;
    sf::Font font;
    sf::Text text;
    sf::Texture iconTexture;
    sf::Sprite icon;
};
