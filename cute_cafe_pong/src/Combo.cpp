#include "Combo.h"

#include <array>
#include <algorithm>

namespace {
constexpr float kIconPosX = 36.f;
constexpr float kIconPosY = 20.f;
constexpr float kIconTargetHeight = 48.f;

bool loadFromCandidates(sf::Font& font, const std::array<const char*, 6>& candidates)
{
    for (const char* path : candidates)
    {
        if (font.loadFromFile(path))
            return true;
    }
    return false;
}

bool loadFromCandidates(sf::Texture& texture, const std::array<const char*, 6>& candidates)
{
    for (const char* path : candidates)
    {
        if (texture.loadFromFile(path))
            return true;
    }
    return false;
}
}

Combo::Combo()
{
    loadFont();
    loadIcon();

    text.setFont(font);
    text.setCharacterSize(32);
    text.setFillColor(sf::Color(255, 248, 247));
    text.setOutlineColor(sf::Color(255, 182, 193));
    text.setOutlineThickness(1.5f);

    icon.setPosition(kIconPosX, kIconPosY);
    icon.setColor(sf::Color::White);

    reset();
}

void Combo::reset()
{
    count = 0;
    updateDisplay();
}

void Combo::increment()
{
    ++count;
    updateDisplay();
}

std::string Combo::getText() const
{
    return "Order Combo x" + std::to_string(count) + " \xF0\x9F\x8D\xB0"; // 🍰
}

void Combo::updateDisplay()
{
    text.setString(getText());

    // Adjust text position to sit just to the right of the icon, vertically centered.
    const sf::FloatRect iconBounds = icon.getGlobalBounds();
    const sf::FloatRect textBounds = text.getLocalBounds();
    text.setOrigin(textBounds.left, textBounds.top);
    const float textX = iconBounds.left + iconBounds.width + 12.f;
    const float textY = iconBounds.top + (iconBounds.height - textBounds.height) * 0.5f - textBounds.top;
    text.setPosition(textX, textY);
}

bool Combo::loadFont()
{
    std::array<const char*, 6> candidates = {
        "assets/sprites/cafe_font.ttf",
        "assets/cafe_font.ttf",
        "../assets/sprites/cafe_font.ttf",
        "../assets/cafe_font.ttf",
        "/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",
        "/usr/share/fonts/truetype/freefont/FreeSansBold.ttf"
    };

    if (!loadFromCandidates(font, candidates))
    {
        return false;
    }
    return true;
}

bool Combo::loadIcon()
{
    std::array<const char*, 6> candidates = {
        "assets/sprites/cake-sprite.png",
        "assets/cake-sprite.png",
        "../assets/sprites/cake-sprite.png",
        "../assets/cake-sprite.png",
        "cute_cafe_pong/assets/sprites/cake-sprite.png",
        "cute_cafe_pong/assets/cake-sprite.png"
    };

    if (!loadFromCandidates(iconTexture, candidates))
        return false;

    iconTexture.setSmooth(true);
    icon.setTexture(iconTexture);

    const sf::Vector2u size = iconTexture.getSize();
    if (size.y > 0)
    {
        const float scale = kIconTargetHeight / static_cast<float>(size.y);
        icon.setScale(scale, scale);
    }
    return true;
}
