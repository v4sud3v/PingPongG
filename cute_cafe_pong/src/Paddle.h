// Module 3: Paddle (AI Opponent)
#pragma once

#include <SFML/Graphics.hpp>

class Paddle {
public:
    Paddle();
    void update(float dt, float targetY);

    sf::FloatRect getBounds() const { return rect.getGlobalBounds(); }
    sf::RectangleShape& getShape() { return rect; }

private:
    sf::RectangleShape rect;  // gray AI paddle
    float speed = 250.f;      // slightly slower than player
};
