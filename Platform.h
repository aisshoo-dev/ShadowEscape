#pragma once
#include <SFML/Graphics.hpp>

enum class PlatformType { Solid, ShadowBarrier };

// Represents both solid floors/platforms and shadow barriers.
class Platform {
public:
    Platform(float x, float y, float w, float h,
             PlatformType type = PlatformType::Solid);

    void draw(sf::RenderWindow& window, float gameTime) const;
    sf::FloatRect getBounds() const;

    float getX() const { return x; }
    float getY() const { return y; }
    float getW() const { return w; }
    float getH() const { return h; }
    PlatformType getType() const { return type; }

private:
    float x, y, w, h;
    PlatformType type;
};
