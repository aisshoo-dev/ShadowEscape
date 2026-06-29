#include "Collectible.h"
#include <cmath>

Collectible::Collectible(float x, float y)
    : Entity(x, y, 14.f, 14.f), collected(false), baseY(y), animTimer(0.f)
{}

void Collectible::update(float dt) {
    animTimer += dt;
    
    y = baseY + std::sin(animTimer * 3.f) * 3.f;
}

void Collectible::draw(sf::RenderWindow& window, float gameTime) const {
    if (collected) return;

    float cx = x + width  / 2.f;
    float cy = y + height / 2.f;
    float r  = width / 2.f;

    // Rotating white diamond outline
    float angle = gameTime * 2.f + static_cast<float>(reinterpret_cast<std::uintptr_t>(this)) * 0.001f;
    float cosA  = std::cos(angle);
    float sinA  = std::sin(angle);

    auto rotate = [&](float px, float py) -> sf::Vector2f {
        return { cx + cosA * px - sinA * py,
                 cy + sinA * px + cosA * py };
    };

    sf::ConvexShape gem(4);
    gem.setPoint(0, rotate(0.f, -r));
    gem.setPoint(1, rotate(r,   0.f));
    gem.setPoint(2, rotate(0.f,  r));
    gem.setPoint(3, rotate(-r,  0.f));
    gem.setFillColor(sf::Color::Transparent);
    gem.setOutlineColor(sf::Color::White);
    gem.setOutlineThickness(1.5f);
    window.draw(gem);

    
    sf::CircleShape dot(2.f);
    dot.setOrigin({ 2.f, 2.f });
    dot.setPosition({ cx, cy });
    dot.setFillColor(sf::Color::White);
    window.draw(dot);
}
