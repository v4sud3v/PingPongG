// Module 3: Paddle (AI Opponent)
#include "Paddle.h"

namespace {
constexpr float kWindowHeight = 600.f;
constexpr float kPaddleX = 740.f;
}

Paddle::Paddle() {
    rect.setSize({20.f, 80.f});
    rect.setFillColor(sf::Color(150, 150, 150)); // gray
    rect.setPosition(kPaddleX, (kWindowHeight - rect.getSize().y) * 0.5f);
}

void Paddle::update(float dt, float targetY) {
    float currentCenterY = rect.getPosition().y + rect.getSize().y * 0.5f;
    float targetCenterY = targetY;

    if (currentCenterY < targetCenterY) {
        rect.move(0.f, speed * dt);
    } else if (currentCenterY > targetCenterY) {
        rect.move(0.f, -speed * dt);
    }

    // Clamp to vertical bounds
    sf::Vector2f pos = rect.getPosition();
    if (pos.y < 0.f) pos.y = 0.f;
    float maxY = kWindowHeight - rect.getSize().y;
    if (pos.y > maxY) pos.y = maxY;
    rect.setPosition(kPaddleX, pos.y);
}
