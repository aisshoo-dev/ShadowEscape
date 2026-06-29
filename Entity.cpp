#include "Entity.h"

Entity::Entity(float x, float y, float w, float h)
    : x(x), y(y), vx(0.f), vy(0.f), width(w), height(h)
{}

sf::FloatRect Entity::getBounds() const {
    return sf::FloatRect({ x, y }, { width, height });
}
