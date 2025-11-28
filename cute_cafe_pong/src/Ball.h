// Module 3: Ball (Food Ball)
#pragma once

#include <SFML/Graphics.hpp>

class Ball {
public:
    Ball();
    void update(float dt);
    void bounceX();
    void bounceY();
    void setSpeed(float s);
    void setPosition(const sf::Vector2f& p);
    void setVelocity(const sf::Vector2f& v);
    void reset();
    void reset(bool startRight);
    bool collideWithPaddle(const sf::FloatRect& rect, bool isLeftPaddle, float paddleVelY = 0.f);
    float getSpeed() const { return speed; }

    sf::FloatRect getBounds() const { return sprite.getGlobalBounds(); }
    sf::Sprite& getSprite() { return sprite; }

    sf::Vector2f getPosition() const { return sprite.getPosition(); }
    sf::Vector2f getVelocity() const { return velocity; }

private:
    sf::Sprite sprite;      // macaron sprite ball
    sf::Texture texture;    // ball texture
    sf::Vector2f velocity;  // movement direction + speed
    sf::Vector2f prevPos;   // previous position for swept collisions
    float speed = 300.f;
    float collisionCooldown = 0.f; // seconds to avoid double-hit
};
