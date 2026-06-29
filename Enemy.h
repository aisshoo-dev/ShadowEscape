#pragma once
#include "Entity.h"
#include "Platform.h"
#include <vector>

enum class EnemyType {
    Spiker,   // Horizontal patrol, gravity
    Bouncer,  // Bounces high off platforms
    Flyer,    // Sine-wave flight, no gravity
    Shooter,  // Horizontal move + vertical bob
    Speeder   // Very fast horizontal
};

class Enemy : public Entity {
public:
    Enemy(float x, float y, EnemyType type, float speed);

    void update(float dt) override;
    void draw(sf::RenderWindow& window, float gameTime) const override;

    // Resolve collision with solid platforms (skip shadow barriers)
    void resolvePlatforms(const std::vector<Platform>& platforms);

    bool isAlive() const     { return alive; }
    void setAlive(bool a)    { alive = a; }
    EnemyType getType() const { return type; }

private:
    EnemyType type;
    float     speed;
    float     timer;     // For animation / sine wave
    float     initialY;  // Base Y for Flyer oscillation
    int       dir;       // Horizontal direction: +1 / -1
    bool      alive;
    bool      onGround;

    void applyGravity(float dt);
    void drawSpiker  (sf::RenderWindow& w, float alpha) const;
    void drawBouncer (sf::RenderWindow& w, float alpha) const;
    void drawFlyer   (sf::RenderWindow& w, float alpha) const;
    void drawShooter (sf::RenderWindow& w, float alpha) const;
    void drawSpeeder (sf::RenderWindow& w, float alpha) const;

    static constexpr float GRAVITY    = 900.f;
    static constexpr float MAX_FALL   = 680.f;
    static constexpr float GAME_W     = 800.f;
};
