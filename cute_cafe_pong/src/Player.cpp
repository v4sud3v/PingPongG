// Module 2: Player (Girl Character)
#include "Player.h"

namespace {
// Desired on-screen height for the sprite
constexpr float kTargetHeight = 80.f;
// Left-side x position
constexpr float kStartX = 50.f;
// Window size used for simple clamping (matches current Game window)
constexpr float kWindowWidth  = 800.f;
constexpr float kWindowHeight = 600.f;
}

Player::Player()
{
    loadTextures();
    setState(State::Idle);

    // Position left side, vertically centered based on current sprite size
    auto bounds = sprite.getGlobalBounds();
    float startY = (kWindowHeight - bounds.height) * 0.5f;
    sprite.setPosition(kStartX, startY);
}

void Player::update(float /*dt*/)
{
    // Clamp to screen bounds
    auto b = sprite.getGlobalBounds();
    sf::Vector2f pos = sprite.getPosition();
    // Vertical clamp
    if (pos.y < 0.f) pos.y = 0.f;
    float maxY = kWindowHeight - b.height;
    if (pos.y > maxY) pos.y = maxY;
    // Horizontal clamp
    if (pos.x < 0.f) pos.x = 0.f;
    float maxX = kWindowWidth - b.width;
    if (pos.x > maxX) pos.x = maxX;
    sprite.setPosition(pos);
}

void Player::moveUp(float dt)
{
    setState(State::Up);
    sprite.move(0.f, -speed * dt);
}

void Player::moveDown(float dt)
{
    setState(State::Down);
    sprite.move(0.f, speed * dt);
}

void Player::moveLeft(float dt)
{
    setState(State::Left);
    sprite.move(-speed * dt, 0.f);
}

void Player::moveRight(float dt)
{
    setState(State::Right);
    sprite.move(speed * dt, 0.f);
}

void Player::setState(State s)
{
    auto it = textures.find(s);
    // Fall back to Idle if requested state not loaded
    if (it == textures.end()) it = textures.find(State::Idle);
    if (it != textures.end())
    {
        sf::Vector2f prevPos = sprite.getPosition();
        sprite.setTexture(it->second, true);

        // Scale sprite to desired on-screen height while keeping aspect ratio
        const auto& tex = it->second;
        sf::Vector2u size = tex.getSize();
        if (size.y > 0)
        {
            float scale = kTargetHeight / static_cast<float>(size.y);
            sprite.setScale(scale, scale);
        }
        sprite.setPosition(prevPos);
    }
}

bool Player::tryLoadTexture(sf::Texture& tex, const std::string& filename) const
{
    // Try multiple base paths to be robust whether run from root or build dir
    static const char* bases[] = {
        "assets/sprites/",
        "../assets/sprites/",
        "../../assets/sprites/",
        "cute_cafe_pong/assets/sprites/"
    };
    for (const char* base : bases)
    {
        if (tex.loadFromFile(std::string(base) + filename))
            return true;
    }
    return false;
}

void Player::loadTextures()
{
    // Map states to the updated sequence 000..007; 008 reserved for optional Win
    struct Entry { State s; const char* file; } entries[] = {
        { State::Idle,  "gayu-sprite000.png" },
        { State::Up,    "gayu-sprite001.png" },
        { State::Down,  "gayu-sprite002.png" },
        { State::Hit,   "gayu-sprite003.png" },
        { State::Sad,   "gayu-sprite004.png" },
        { State::Happy, "gayu-sprite005.png" },
        { State::Left,  "gayu-sprite006.png" },
        { State::Right, "gayu-sprite007.png" },
        { State::Win,   "gayu-sprite008.png" } // optional future
    };

    for (const auto& e : entries)
    {
        sf::Texture tex;
        if (tryLoadTexture(tex, e.file))
        {
            tex.setSmooth(true);
            textures.emplace(e.s, std::move(tex));
        }
    }
}

