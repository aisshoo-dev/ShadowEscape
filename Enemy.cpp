#include "Enemy.h"
#include <cmath>
#include <algorithm>

static sf::Vector2f enemySize(EnemyType t) {
    switch (t) {
        case EnemyType::Spiker:  return { 14.f, 14.f };
        case EnemyType::Bouncer: return { 16.f, 16.f };
        case EnemyType::Flyer:   return { 14.f, 14.f };
        case EnemyType::Shooter: return { 16.f, 16.f };
        case EnemyType::Speeder: return { 10.f, 10.f };
    }
    return { 14.f, 14.f };
}

Enemy::Enemy(float x, float y, EnemyType type, float speed)
    : Entity(x, y, enemySize(type).x, enemySize(type).y),
      type(type), speed(speed), timer(0.f), initialY(y),
      dir(-1), alive(true), onGround(false)
{
    vx = (type == EnemyType::Speeder || type == EnemyType::Spiker) ? -speed : 0.f;
}

void Enemy::update(float dt) {
    if (!alive) return;
    timer += dt;

    switch (type) {
        case EnemyType::Spiker:
            x += vx * dt;
            if (x < 0.f)              { x = 0.f;              vx =  speed; dir =  1; }
            if (x + width > GAME_W)   { x = GAME_W - width;   vx = -speed; dir = -1; }
            applyGravity(dt);
            break;

        case EnemyType::Bouncer:
            x += dir * speed * dt;
            if (x < 0.f)            { x = 0.f;            dir =  1; }
            if (x + width > GAME_W) { x = GAME_W - width; dir = -1; }
            applyGravity(dt);
            break;

        case EnemyType::Flyer:
            
            x += dir * speed * dt;
            if (x < 10.f)           { x = 10.f;           dir =  1; }
            if (x + width > GAME_W - 10.f) { x = GAME_W - 10.f - width; dir = -1; }
            y = initialY + std::sin(timer * 2.5f) * 50.f;
            vy = 0.f;
            break;

        case EnemyType::Shooter:
            x += dir * speed * dt;
            if (x < 0.f)            { x = 0.f;            dir =  1; }
            if (x + width > GAME_W) { x = GAME_W - width; dir = -1; }
            applyGravity(dt);
            
            y += std::sin(timer * 3.f) * 18.f * dt;
            break;

        case EnemyType::Speeder:
            x += vx * dt;
            if (x < 0.f)            { x = 0.f;            vx =  speed; dir =  1; }
            if (x + width > GAME_W) { x = GAME_W - width; vx = -speed; dir = -1; }
            applyGravity(dt);
            break;
    }
}

void Enemy::applyGravity(float dt) {
    vy = std::min(vy + GRAVITY * dt, MAX_FALL);
    y += vy * dt;
}


void Enemy::resolvePlatforms(const std::vector<Platform>& platforms) {
    onGround = false;
    sf::FloatRect b = getBounds();

    for (const auto& p : platforms) {
        if (p.getType() == PlatformType::ShadowBarrier) continue;

        sf::FloatRect pb = p.getBounds();
        bool overlapX = b.position.x < pb.position.x + pb.size.x &&
                        b.position.x + b.size.x > pb.position.x;
        bool overlapY = b.position.y < pb.position.y + pb.size.y &&
                        b.position.y + b.size.y > pb.position.y;

        if (overlapX && overlapY) {
            float overlapTop = (b.position.y + b.size.y) - pb.position.y;
            float overlapBot = (pb.position.y + pb.size.y) - b.position.y;

            if (vy >= 0.f && overlapTop < overlapBot) {
                y -= overlapTop;
                
                if (type == EnemyType::Bouncer && overlapTop > 1.f) {
                    vy = -speed * 4.5f;
                } else {
                    vy = 0.f;
                }
                onGround = true;
                b = getBounds(); 
            }
        }
    }
}


void Enemy::draw(sf::RenderWindow& window, float gameTime) const {
    if (!alive) return;
    float alpha = 255.f;
    switch (type) {
        case EnemyType::Spiker:  drawSpiker (window, alpha); break;
        case EnemyType::Bouncer: drawBouncer(window, alpha); break;
        case EnemyType::Flyer:   drawFlyer  (window, alpha); break;
        case EnemyType::Shooter: drawShooter(window, alpha); break;
        case EnemyType::Speeder: drawSpeeder(window, alpha); break;
    }
}


void Enemy::drawSpiker(sf::RenderWindow& w, float alpha) const {
    auto a = static_cast<std::uint8_t>(alpha);
    float cx = x + width / 2.f, cy = y + height / 2.f;
    float r = width / 2.f;

    sf::ConvexShape diamond(4);
    diamond.setPoint(0, { cx,   y });
    diamond.setPoint(1, { x + width, cy });
    diamond.setPoint(2, { cx,   y + height });
    diamond.setPoint(3, { x,    cy });
    diamond.setFillColor(sf::Color(255, 255, 255, a));
    w.draw(diamond);

    
    sf::RectangleShape eye({ 4.f, 4.f });
    eye.setPosition({ cx - 2.f, cy - 2.f });
    eye.setFillColor(sf::Color(0, 0, 0, a));
    w.draw(eye);
}


void Enemy::drawBouncer(sf::RenderWindow& w, float alpha) const {
    auto a = static_cast<std::uint8_t>(alpha);
    float r = width / 2.f;
    float cx = x + r, cy = y + r;

    sf::CircleShape circle(r);
    circle.setOrigin({ r, r });
    circle.setPosition({ cx, cy });
    circle.setFillColor(sf::Color(210, 210, 210, a));
    w.draw(circle);

    
    for (int i = -1; i <= 1; i += 2) {
        sf::CircleShape eye(2.f);
        eye.setOrigin({ 2.f, 2.f });
        eye.setPosition({ cx + i * 3.f, cy - 2.f });
        eye.setFillColor(sf::Color(0, 0, 0, a));
        w.draw(eye);
    }

    
    for (int i = -1; i <= 1; ++i) {
        sf::RectangleShape frownPt({ 2.f, 2.f });
        frownPt.setPosition({ cx + i * 2.f - 1.f, cy + 3.f + std::abs(i) * 1.5f });
        frownPt.setFillColor(sf::Color(0, 0, 0, a));
        w.draw(frownPt);
    }
}


void Enemy::drawFlyer(sf::RenderWindow& w, float alpha) const {
    auto a = static_cast<std::uint8_t>(alpha);
    float cx = x + width / 2.f, cy = y + height / 2.f;

    sf::ConvexShape tri(3);
    if (dir > 0) {
        tri.setPoint(0, { x + width, cy });
        tri.setPoint(1, { x, y });
        tri.setPoint(2, { x, y + height });
    } else {
        tri.setPoint(0, { x, cy });
        tri.setPoint(1, { x + width, y });
        tri.setPoint(2, { x + width, y + height });
    }
    tri.setFillColor(sf::Color(190, 190, 190, a));
    w.draw(tri);

    
    float eyeX = (dir > 0) ? x + width - 4.f : x + 2.f;
    sf::RectangleShape eye({ 3.f, 3.f });
    eye.setPosition({ eyeX, cy - 1.f });
    eye.setFillColor(sf::Color(0, 0, 0, a));
    w.draw(eye);
}


void Enemy::drawShooter(sf::RenderWindow& w, float alpha) const {
    auto a = static_cast<std::uint8_t>(alpha);
    float cx = x + width / 2.f, cy = y + height / 2.f;

    
    sf::RectangleShape body({ width, height });
    body.setPosition({ x, y });
    body.setFillColor(sf::Color(180, 180, 180, a));
    w.draw(body);

    
    float barrelX = (dir > 0) ? x + width : x - 6.f;
    sf::RectangleShape barrel({ 6.f, 4.f });
    barrel.setPosition({ barrelX, cy - 2.f });
    barrel.setFillColor(sf::Color(255, 255, 255, a));
    w.draw(barrel);

    
    sf::RectangleShape eye({ 6.f, 6.f });
    eye.setPosition({ cx - 3.f, cy - 4.f });
    eye.setFillColor(sf::Color(0, 0, 0, a));
    w.draw(eye);

    sf::RectangleShape pupil({ 2.f, 3.f });
    pupil.setPosition({ cx - 1.f, cy - 3.f });
    pupil.setFillColor(sf::Color(255, 255, 255, a));
    w.draw(pupil);
}


void Enemy::drawSpeeder(sf::RenderWindow& w, float alpha) const {
    auto a = static_cast<std::uint8_t>(alpha);
    float cx = x + width / 2.f, cy = y + height / 2.f;

    sf::ConvexShape wedge(4);
    if (dir > 0) {
        wedge.setPoint(0, { x + width, cy });
        wedge.setPoint(1, { x, y });
        wedge.setPoint(2, { x + 3.f, cy });
        wedge.setPoint(3, { x, y + height });
    } else {
        wedge.setPoint(0, { x, cy });
        wedge.setPoint(1, { x + width, y });
        wedge.setPoint(2, { x + width - 3.f, cy });
        wedge.setPoint(3, { x + width, y + height });
    }
    wedge.setFillColor(sf::Color(230, 230, 230, a));
    w.draw(wedge);

    
    for (int i = 0; i < 3; ++i) {
        float lx = (dir > 0) ? x - (6.f + i * 4.f) : x + width + (6.f + i * 4.f);
        sf::RectangleShape line({ 4.f, 1.5f });
        line.setPosition({ lx, cy - 2.f + i * 2.f });
        line.setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(120 - i * 30)));
        w.draw(line);
    }
}
