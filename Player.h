#pragma once
#include "Entity.h"
#include "Platform.h"
#include <vector>


// Inheritance, Encapsulation
class Player : public Entity {
public:
    Player(float startX, float startY);

    void update(float dt) override;
    void draw(sf::RenderWindow& window, float gameTime) const override;

    void handleInput();
    void applyGravity(float dt);
    void resolvePlatforms(const std::vector<Platform>& platforms);

    bool takeDamage();
    void respawn(float rx, float ry);
    void toggleShadow();

    void addScore(int pts) { score += pts; }

    bool  isShadowMode()       const { return shadowMode; }
    bool  isInvincible()       const { return invincible; }
    bool  isOnGround()         const { return onGround; }
    int   getLives()           const { return lives; }
    int   getScore()           const { return score; }
    float getShadowTimer()     const { return shadowTimer; }
    float getShadowCooldown()  const { return shadowCooldown; }

private:
    bool  onGround;
    float coyoteTimer;
    float jumpBufferTimer;

    bool  shadowMode;
    float shadowTimer;
    float shadowCooldown;

    bool  invincible;
    float invincibleTimer;

    int   lives;
    int   score;

    float animTimer;
    bool  facingRight;
    float startX, startY;

    static constexpr float SPEED         = 200.f;
    static constexpr float JUMP_VEL      = -460.f;
    static constexpr float GRAVITY       = 900.f;
    static constexpr float MAX_FALL      = 680.f;
    static constexpr float SHADOW_DUR    = 5.f;
    static constexpr float SHADOW_CD     = 7.f;
    static constexpr float INVINC_DUR    = 2.f;
    static constexpr float COYOTE_TIME   = 0.1f;
    static constexpr float JUMP_BUF_TIME = 0.1f;
    static constexpr float GAME_W        = 800.f;
};
