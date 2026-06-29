#pragma once
#include "Entity.h"


class Collectible : public Entity {
public:
    Collectible(float x, float y);

    void update(float dt) override;
    void draw(sf::RenderWindow& window, float gameTime) const override;

    bool isCollected() const { return collected; }
    void collect()           { collected = true; }

private:
    bool  collected;
    float baseY;     
    float animTimer;
};
