// Module 3: Ball (Food Ball)
#include "Ball.h"
#include <cmath>
#include <algorithm>
#include <random>

namespace {
constexpr float kWindowWidth  = 800.f;
constexpr float kWindowHeight = 600.f;
constexpr float kMinVerticalFrac = 0.2f; // ensure ball always has some vertical movement

std::mt19937& rng()
{
    static std::mt19937 gen{std::random_device{}()};
    return gen;
}

float ensureVerticalRange(float vy, float speed)
{
    float minY = speed * kMinVerticalFrac;
    if (std::abs(vy) < minY)
        vy = (vy >= 0.f ? 1.f : -1.f) * minY;
    return vy;
}
}

Ball::Ball() {
    // Load macaron sprite; try robust paths
    auto tryLoad = [&](const std::string& file) {
        static const char* bases[] = {
            "assets/sprites/",
            "assets/",
            "../assets/sprites/",
            "../assets/",
            "cute_cafe_pong/assets/sprites/"
        };
        for (const char* base : bases) {
            if (texture.loadFromFile(std::string(base) + file)) return true;
        }
        return false;
    };
    if (tryLoad("macaron-sprite.png")) {
        texture.setSmooth(true);
        sprite.setTexture(texture);
        // Scale to roughly 16px height
        sf::Vector2u sz = texture.getSize();
        if (sz.y > 0) {
            float scale = 16.f / static_cast<float>(sz.y);
            sprite.setScale(scale, scale);
        }
    } else {
        // Fallback: simple yellow circle textureless
        sf::Image img;
        img.create(16, 16, sf::Color::Yellow);
        texture.loadFromImage(img);
        sprite.setTexture(texture);
    }

    setPosition({400.f, 300.f});
    // Start direction diagonal (45°)
    velocity = {speed * 0.707f, speed * 0.707f};
}

void Ball::update(float dt) {
    prevPos = sprite.getPosition();
    sprite.move(velocity * dt);
    if (collisionCooldown > 0.f) collisionCooldown -= dt;

    // Keep velocity magnitude equal to speed (prevents slowdowns after angle tweaks)
    float mag = std::sqrt(velocity.x * velocity.x + velocity.y * velocity.y);
    if (mag > 0.0001f) {
        float scale = speed / mag;
        velocity.x *= scale;
        velocity.y *= scale;
    }

    // Bounce on top/bottom
    float y = sprite.getPosition().y;
    auto b = sprite.getGlobalBounds();
    if (y <= 0.f && velocity.y < 0.f) {
        sprite.setPosition(sprite.getPosition().x, 0.f);
        prevPos = sprite.getPosition();
        bounceY();
    } else if (y + b.height >= kWindowHeight && velocity.y > 0.f) {
        sprite.setPosition(sprite.getPosition().x, kWindowHeight - b.height);
        prevPos = sprite.getPosition();
        bounceY();
    }

}

void Ball::bounceX() { velocity.x = -velocity.x; }
void Ball::bounceY() {
    velocity.y = -velocity.y;
    velocity.y = ensureVerticalRange(velocity.y, speed);
}
void Ball::setSpeed(float s)
{
    speed = std::max(50.f, s);
    float mag = std::sqrt(velocity.x * velocity.x + velocity.y * velocity.y);
    if (mag > 0.0001f)
    {
        float scale = speed / mag;
        velocity.x *= scale;
        velocity.y *= scale;
    }
    velocity.y = ensureVerticalRange(velocity.y, speed);
}

void Ball::setPosition(const sf::Vector2f& p) {
    sprite.setPosition(p);
    prevPos = p;
}
void Ball::setVelocity(const sf::Vector2f& v) { velocity = v; }

void Ball::reset()
{
    std::uniform_int_distribution<int> dirDist(0, 1);
    reset(dirDist(rng()) == 1);
}

void Ball::reset(bool startRight)
{
    // Center the ball in the playfield
    sprite.setPosition(kWindowWidth * 0.5f, kWindowHeight * 0.5f);
    sf::FloatRect bounds = sprite.getGlobalBounds();
    sprite.setPosition(kWindowWidth * 0.5f - bounds.width * 0.5f, kWindowHeight * 0.5f - bounds.height * 0.5f);
    prevPos = sprite.getPosition();

    const float dirX = startRight ? 1.f : -1.f;
    std::uniform_real_distribution<float> vertDist(-0.6f, 0.6f);
    float vy = speed * vertDist(rng());
    vy = ensureVerticalRange(vy, speed);
    velocity = {speed * dirX, vy};
    collisionCooldown = 0.f;
}

bool Ball::collideWithPaddle(const sf::FloatRect& rect, bool isLeftPaddle, float paddleVelY) {
    sf::FloatRect b = sprite.getGlobalBounds();
    if (collisionCooldown > 0.f) return false;
    // Basic AABB intersection; avoid tunneling by checking expanded bounds
    sf::FloatRect prevBounds(prevPos.x, prevPos.y, b.width, b.height);
    sf::FloatRect swept;
    swept.left = std::min(prevBounds.left, b.left);
    swept.top = std::min(prevBounds.top, b.top);
    float right = std::max(prevBounds.left + prevBounds.width, b.left + b.width);
    float bottom = std::max(prevBounds.top + prevBounds.height, b.top + b.height);
    swept.width = right - swept.left;
    swept.height = bottom - swept.top;
    if (!(b.intersects(rect) || swept.intersects(rect))) return false;

    // Only collide when moving towards the paddle to avoid jitter
    if (isLeftPaddle && velocity.x >= 0.f) return false;
    if (!isLeftPaddle && velocity.x <= 0.f) return false;

    collisionCooldown = 0.05f; // small cooldown to prevent multi-hit per frame

    // Compute bounce angle based on impact position relative to paddle center
    float ballCenterY = b.top + b.height * 0.5f;
    float paddleCenterY = rect.top + rect.height * 0.5f;
    float offset = (ballCenterY - paddleCenterY) / (rect.height * 0.5f); // -1..1
    // Clamp offset to avoid extreme vertical shots
    if (offset < -1.f) offset = -1.f;
    if (offset > 1.f) offset = 1.f;

    // Set horizontal direction explicitly based on paddle side
    // Base outgoing components
    float vx = (isLeftPaddle ? std::abs(velocity.x) : -std::abs(velocity.x));
    float vy = speed * 0.7f * offset;
    // Add spin from paddle vertical velocity
    vy += 0.15f * paddleVelY;
    // Limit extreme vertical component
    const float maxFrac = 0.9f; // cap vertical proportion of speed
    if (std::abs(vy) > speed * maxFrac) {
        vy = (vy > 0 ? 1.f : -1.f) * speed * maxFrac;
    }
    vy = ensureVerticalRange(vy, speed);
    velocity = {vx, vy};

    // Resolve contact: place ball just outside the paddle
    if (isLeftPaddle) {
        float newX = rect.left + rect.width + 1.f;
        sprite.setPosition(newX, sprite.getPosition().y);
    } else {
        sf::FloatRect nb = sprite.getGlobalBounds();
        float newX = rect.left - nb.width - 1.f;
        sprite.setPosition(newX, sprite.getPosition().y);
    }
    prevPos = sprite.getPosition();
    return true;
}
