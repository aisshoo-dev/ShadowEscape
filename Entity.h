#pragma once
#include <SFML/Graphics.hpp>

// ─── Abstract Base Class ────────────────────────────────────────────────────
// Abstract Classes, Encapsulation, Polymorphism
class Entity {
public:
    Entity(float x, float y, float w, float h);
    virtual ~Entity() = default;

    // Pure virtual functions — subclasses MUST implement
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& window, float gameTime) const = 0;

    sf::FloatRect getBounds() const;

    // Accessors (Encapsulation)
    float getX()  const { return x; }
    float getY()  const { return y; }
    float getVX() const { return vx; }
    float getVY() const { return vy; }
    float getW()  const { return width; }
    float getH()  const { return height; }

    void setX(float x_)   { x  = x_; }
    void setY(float y_)   { y  = y_; }
    void setVX(float vx_) { vx = vx_; }
    void setVY(float vy_) { vy = vy_; }

protected:
    float x, y;       // Position (top-left)
    float vx, vy;     // Velocity
    float width, height;
};
