#include "Player.h"
#include <SFML/Window/Keyboard.hpp>
#include <cmath>
#include <algorithm>

Player::Player(float startX, float startY)
    : Entity(startX, startY, 24.f, 52.f),
      onGround(false), coyoteTimer(0.f), jumpBufferTimer(0.f),
      shadowMode(false), shadowTimer(0.f), shadowCooldown(0.f),
      invincible(false), invincibleTimer(0.f),
      lives(3), score(0),
      animTimer(0.f), facingRight(true),
      startX(startX), startY(startY)
{}


void Player::handleInput() {
    using Key = sf::Keyboard::Key;

    bool left  = sf::Keyboard::isKeyPressed(Key::Left)  || sf::Keyboard::isKeyPressed(Key::A);
    bool right = sf::Keyboard::isKeyPressed(Key::Right) || sf::Keyboard::isKeyPressed(Key::D);
    bool jump  = sf::Keyboard::isKeyPressed(Key::Space) || sf::Keyboard::isKeyPressed(Key::Up) || sf::Keyboard::isKeyPressed(Key::W);

    vx = 0.f;
    if (left)  { vx = -SPEED; facingRight = false; }
    if (right) { vx =  SPEED; facingRight = true;  }

    if (jump) jumpBufferTimer = JUMP_BUF_TIME;
}


void Player::update(float dt) {
    animTimer += dt;

    
    if (shadowMode) {
        shadowTimer -= dt;
        if (shadowTimer <= 0.f) {
            shadowMode    = false;
            shadowTimer   = 0.f;
            shadowCooldown = SHADOW_CD;
        }
    } else if (shadowCooldown > 0.f) {
        shadowCooldown -= dt;
        if (shadowCooldown < 0.f) shadowCooldown = 0.f;
    }

   
    if (invincible) {
        invincibleTimer -= dt;
        if (invincibleTimer <= 0.f) invincible = false;
    }

  
    jumpBufferTimer -= dt;
    if (jumpBufferTimer < 0.f) jumpBufferTimer = 0.f;

    
    coyoteTimer -= dt;
    if (coyoteTimer < 0.f) coyoteTimer = 0.f;

    
    if (jumpBufferTimer > 0.f && coyoteTimer > 0.f) {
        vy             = JUMP_VEL;
        jumpBufferTimer = 0.f;
        coyoteTimer     = 0.f;
    }

   
    x = std::max(0.f, std::min(x, GAME_W - width));
}


void Player::applyGravity(float dt) {
    vy = std::min(vy + GRAVITY * dt, MAX_FALL);
}


void Player::resolvePlatforms(const std::vector<Platform>& platforms) {
    bool wasOnGround = onGround;
    onGround = false;

    // Move X first
    x += vx * (1.f / 60.f); 
    sf::FloatRect b = getBounds();

    for (const auto& p : platforms) {
        
        if (p.getType() == PlatformType::ShadowBarrier && shadowMode) continue;

        sf::FloatRect pb = p.getBounds();
        bool ox = b.position.x < pb.position.x + pb.size.x &&
                  b.position.x + b.size.x > pb.position.x;
        bool oy = b.position.y < pb.position.y + pb.size.y &&
                  b.position.y + b.size.y > pb.position.y;

        if (ox && oy) {
            float overlapTop = (b.position.y + b.size.y) - pb.position.y;
            float overlapBot = (pb.position.y + pb.size.y) - b.position.y;
            float overlapL   = (b.position.x + b.size.x)  - pb.position.x;
            float overlapR   = (pb.position.x + pb.size.x) - b.position.x;

            float minY = std::min(overlapTop, overlapBot);
            float minX = std::min(overlapL, overlapR);

            if (minY < minX) {
                
                if (vy >= 0.f && overlapTop < overlapBot) {
                    y       -= overlapTop;
                    vy       = 0.f;
                    onGround = true;
                } else if (vy < 0.f) {
                    y  += overlapBot;
                    vy  = 0.f;
                }
            } else {
               
                if (vx > 0.f) x -= overlapL;
                else           x += overlapR;
                vx = 0.f;
            }
            b = getBounds();
        }
    }

    if (onGround) coyoteTimer = COYOTE_TIME;
    else if (wasOnGround) coyoteTimer = COYOTE_TIME; // just left ground
}


bool Player::takeDamage() {
    if (invincible) return false;
    --lives;
    if (lives <= 0) return true; // dead
    invincible      = true;
    invincibleTimer = INVINC_DUR;
    respawn(startX, startY);
    return false;
}

void Player::respawn(float rx, float ry) {
    x  = rx; y  = ry;
    vx = 0.f; vy = 0.f;
    shadowMode    = false;
    shadowTimer   = 0.f;
    shadowCooldown = 0.f;
    onGround = false;
}

void Player::toggleShadow() {
    if (shadowMode) {
        // Deactivate early
        shadowMode     = false;
        shadowTimer    = 0.f;
        shadowCooldown = SHADOW_CD;
    } else if (shadowCooldown <= 0.f) {
        // Activate
        shadowMode   = true;
        shadowTimer  = SHADOW_DUR;
    }
}

// silhouette character 
void Player::draw(sf::RenderWindow& window, float gameTime) const {
    // Flicker when invincible
    if (invincible && (static_cast<int>(gameTime * 10.f) % 2 == 0)) return;

    auto alpha = static_cast<std::uint8_t>(shadowMode ? 110 : 255);
    sf::Color fill(255, 255, 255, alpha);
    sf::Color black(0,   0,   0,  alpha);

    float bounce   = onGround ? std::sin(gameTime * 9.f) * 2.5f : 0.f;
    float armSwing = onGround ? std::sin(gameTime * 9.f) * 3.f  : 0.f;
    float fdir     = facingRight ? 1.f : -1.f;

    auto rect = [&](float rx, float ry, float rw, float rh, sf::Color c) {
        sf::RectangleShape r({ rw, rh });
        r.setPosition({ rx, ry });
        r.setFillColor(c);
        window.draw(r);
    };

    // Head
    rect(x + 5.f,  y,           14.f, 13.f, fill);
    // Body
    rect(x + 4.f,  y + 13.f,   16.f, 21.f, fill);
    // Arms
    rect(x,        y + 15.f + armSwing * fdir,  4.f, 14.f, fill);
    rect(x + 20.f, y + 15.f - armSwing * fdir,  4.f, 14.f, fill);
    // Legs (opposite bounce for walk cycle)
    rect(x + 5.f,  y + 34.f + bounce,  5.f, 18.f, fill);
    rect(x + 14.f, y + 34.f - bounce,  5.f, 18.f, fill);

    // Eyes (black holes in the white head)
    rect(x + 7.f,  y + 3.f,  4.f, 5.f, black);
    rect(x + 13.f, y + 3.f,  4.f, 5.f, black);
    // White pupils
    rect(x + 8.f,  y + 4.f,  1.f, 2.f, fill);
    rect(x + 14.f, y + 4.f,  1.f, 2.f, fill);

    // Shadow mode aura: white pulsing outline around player
    if (shadowMode) {
        float pulse = 0.5f + 0.5f * std::sin(gameTime * 6.f);
        auto  auraAlpha = static_cast<std::uint8_t>(80.f * pulse);
        sf::RectangleShape aura({ width + 8.f, height + 8.f });
        aura.setPosition({ x - 4.f, y - 4.f });
        aura.setFillColor(sf::Color::Transparent);
        aura.setOutlineColor(sf::Color(255, 255, 255, auraAlpha));
        aura.setOutlineThickness(2.f);
        window.draw(aura);
    }
}
