#include "Game.h"
#include <SFML/Window/Keyboard.hpp>
#include <cmath>
#include <algorithm>
#include <vector>
#include <string>

// ── Constructor ───────────────────────────────────────────────────────────────
Game::Game()
    : window(sf::VideoMode({ WIN_W, WIN_H }), "Shadow Escape"),
      gameTime(0.f),
      state(GameState::Playing),
      stateTimer(0.f),
      player(60.f, 448.f),
      level()
{
    window.setFramerateLimit(60);
    // Sync player start with level 1
    sf::Vector2f ps = level.getPlayerStart();
    player.setX(ps.x);
    player.setY(ps.y);
}

// ── Helpers ───────────────────────────────────────────────────────────────────
bool Game::rectsOverlap(sf::FloatRect a, sf::FloatRect b) const {
    return a.position.x < b.position.x + b.size.x &&
           a.position.x + a.size.x > b.position.x &&
           a.position.y < b.position.y + b.size.y &&
           a.position.y + a.size.y > b.position.y;
}

void Game::restart() {
    level.load(1);
    sf::Vector2f ps = level.getPlayerStart();
    player = Player(ps.x, ps.y);
    state     = GameState::Playing;
    stateTimer = 0.f;
    gameTime   = 0.f;
}

// ── Main loop ─────────────────────────────────────────────────────────────────
void Game::run() {
    while (window.isOpen()) {
        float dt = std::min(clock.restart().asSeconds(), 0.05f);

        handleEvents();
        update(dt);
        draw();
    }
}

// ── Events ────────────────────────────────────────────────────────────────────
void Game::handleEvents() {
    while (const std::optional<sf::Event> event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>()) {
            window.close();
            return;
        }

        if (const auto* kp = event->getIf<sf::Event::KeyPressed>()) {
            using Key = sf::Keyboard::Key;

            // Shadow mode toggle (Q or Shift)
            if (state == GameState::Playing &&
                (kp->code == Key::Q || kp->code == Key::LShift || kp->code == Key::RShift)) {
                if (player.isShadowMode()) {
                    // Deactivate
                    player.setVX(0.f); // will be reset on update anyway
                    // Force-off via public interface — handled inside Player::update
                    // We signal by setting shadowTimer=0 indirectly through Player API:
                    // (Player handles toggle via its own flag — expose a toggle method)
                } else if (player.getShadowCooldown() <= 0.f) {
                    // Activate — also via Player toggle
                }
                player.toggleShadow();
            }

            // Restart on game-over / win
            if ((state == GameState::GameOver || state == GameState::Win) &&
                (kp->code == Key::Space || kp->code == Key::Enter)) {
                restart();
            }

            // Next level on level-complete
            if (state == GameState::LevelComplete && kp->code == Key::Space) {
                if (level.getCurrentLevel() >= 5) {
                    state = GameState::Win;
                } else {
                    level.nextLevel();
                    sf::Vector2f ps = level.getPlayerStart();
                    player.respawn(ps.x, ps.y);
                    state = GameState::Playing;
                }
            }

            if (kp->code == Key::Escape) window.close();
        }
    }
}

// ── Update ────────────────────────────────────────────────────────────────────
void Game::update(float dt) {
    if (state != GameState::Playing) {
        stateTimer += dt;
        return;
    }

    gameTime += dt;

    // Player input + physics
    player.handleInput();
    player.applyGravity(dt);

    // Move player
    player.setX(player.getX() + player.getVX() * dt);
    player.setY(player.getY() + player.getVY() * dt);

    // Resolve player-platform collisions
    player.resolvePlatforms(level.getPlatforms());

    // Kill player if fell off screen
    if (player.getY() > WIN_H + 80.f) {
        if (player.takeDamage()) {
            state = GameState::GameOver;
            return;
        }
        sf::Vector2f ps = level.getPlayerStart();
        player.respawn(ps.x, ps.y);
    }

    player.update(dt);

    // Update enemies
    for (auto& e : level.getEnemies()) {
        if (!e.isAlive()) continue;
        e.update(dt);
        e.resolvePlatforms(level.getPlatforms());
    }

    // Update collectibles (floating animation)
    level.update(dt);

    // Check all collisions
    checkCollisions();
}

// ── Collision detection ───────────────────────────────────────────────────────
void Game::checkCollisions() {
    sf::FloatRect pb = player.getBounds();

    // Enemy collisions
    for (auto& e : level.getEnemies()) {
        if (!e.isAlive()) continue;
        if (rectsOverlap(pb, e.getBounds())) {
            if (player.takeDamage()) {
                state = GameState::GameOver;
                return;
            }
        }
    }

    // Collectible collisions
    for (auto& c : level.getCollectibles()) {
        if (c.isCollected()) continue;
        if (rectsOverlap(pb, c.getBounds())) {
            c.collect();
            player.addScore(100);
        }
    }

    // Exit zone
    if (rectsOverlap(pb, level.getExitZone())) {
        player.addScore(100); // level bonus
        state      = GameState::LevelComplete;
        stateTimer = 0.f;
        if (level.getCurrentLevel() >= 5) {
            state = GameState::Win;
        }
    }
}

// ── Background grid ───────────────────────────────────────────────────────────
void Game::drawBackground(){
    window.clear(sf::Color::Black);

    // Subtle dot grid
    for (unsigned x = 0; x < WIN_W; x += 40) {
        for (unsigned y = 0; y < WIN_H; y += 40) {
            sf::RectangleShape dot({ 1.f, 1.f });
            dot.setPosition({ static_cast<float>(x), static_cast<float>(y) });
            dot.setFillColor(sf::Color(30, 30, 30));
            window.draw(dot);
        }
    }
}

// ── HUD ───────────────────────────────────────────────────────────────────────
void Game::drawHUD(){
    // Top bar background
    sf::RectangleShape bar({ static_cast<float>(WIN_W), 38.f });
    bar.setFillColor(sf::Color(0, 0, 0, 200));
    window.draw(bar);

    // Top separator line
    sf::RectangleShape sep({ static_cast<float>(WIN_W), 1.f });
    sep.setPosition({ 0.f, 38.f });
    sep.setFillColor(sf::Color(60, 60, 60));
    window.draw(sep);

    // Lives — small diamond shapes
    for (int i = 0; i < 3; ++i) {
        sf::Color c = (i < player.getLives()) ? sf::Color::White : sf::Color(40, 40, 40);
        sf::ConvexShape heart(4);
        float hx = 12.f + i * 22.f, hy = 14.f;
        heart.setPoint(0, { hx + 6.f, hy });
        heart.setPoint(1, { hx + 12.f, hy + 7.f });
        heart.setPoint(2, { hx + 6.f, hy + 14.f });
        heart.setPoint(3, { hx, hy + 7.f });
        heart.setFillColor(c);
        window.draw(heart);
    }

    // Level dots (right side)
    for (int i = 0; i < 5; ++i) {
        sf::Color dc = (i < level.getCurrentLevel()) ? sf::Color::White : sf::Color(40, 40, 40);
        sf::CircleShape dot(4.f);
        dot.setOrigin({ 4.f, 4.f });
        dot.setPosition({ static_cast<float>(WIN_W) - 20.f - i * 16.f, 19.f });
        dot.setFillColor(dc);
        window.draw(dot);
    }

    // Score bar (centre) — small rectangles representing score
    int scoreFill = std::min(player.getScore(), 1000);
    float barW = 200.f;
    float barX = WIN_W / 2.f - barW / 2.f;

    sf::RectangleShape scoreBg({ barW, 8.f });
    scoreBg.setPosition({ barX, 15.f });
    scoreBg.setFillColor(sf::Color(30, 30, 30));
    window.draw(scoreBg);

    sf::RectangleShape scoreFillRect({ barW * scoreFill / 1000.f, 8.f });
    scoreFillRect.setPosition({ barX, 15.f });
    scoreFillRect.setFillColor(sf::Color::White);
    window.draw(scoreFillRect);

    // Gems collected indicator (small diamonds)
    int total = level.getTotalGems();
    int collected = level.getCollectedGems();
    for (int i = 0; i < total; ++i) {
        sf::Color gc = (i < collected) ? sf::Color::White : sf::Color(40, 40, 40);
        sf::ConvexShape gem(4);
        float gx = barX + i * 16.f, gy = 27.f;
        gem.setPoint(0, { gx + 5.f, gy });
        gem.setPoint(1, { gx + 10.f, gy + 5.f });
        gem.setPoint(2, { gx + 5.f,  gy + 10.f });
        gem.setPoint(3, { gx,         gy + 5.f });
        gem.setFillColor(gc);
        window.draw(gem);
    }

    // Shadow mode bar (bottom)
    float smBarW = 160.f;
    float smBarX = WIN_W / 2.f - smBarW / 2.f;
    float smBarY = WIN_H - 22.f;

    sf::RectangleShape smBg({ smBarW, 10.f });
    smBg.setPosition({ smBarX, smBarY });
    smBg.setFillColor(sf::Color(20, 20, 20));
    window.draw(smBg);

    if (player.isShadowMode()) {
        float frac = player.getShadowTimer() / 5.f;
        sf::RectangleShape smFill({ smBarW * frac, 10.f });
        smFill.setPosition({ smBarX, smBarY });
        smFill.setFillColor(sf::Color::White);
        window.draw(smFill);
    } else if (player.getShadowCooldown() > 0.f) {
        float frac = 1.f - player.getShadowCooldown() / 7.f;
        sf::RectangleShape smFill({ smBarW * frac, 10.f });
        smFill.setPosition({ smBarX, smBarY });
        smFill.setFillColor(sf::Color(80, 80, 80));
        window.draw(smFill);
    } else {
        // Ready — full white bar
        sf::RectangleShape smFill({ smBarW, 10.f });
        smFill.setPosition({ smBarX, smBarY });
        smFill.setFillColor(sf::Color(140, 140, 140));
        window.draw(smFill);
    }

    // Shadow mode border
    sf::RectangleShape smBorder({ smBarW + 4.f, 14.f });
    smBorder.setPosition({ smBarX - 2.f, smBarY - 2.f });
    smBorder.setFillColor(sf::Color::Transparent);
    smBorder.setOutlineColor(sf::Color(80, 80, 80));
    smBorder.setOutlineThickness(1.f);
    window.draw(smBorder);
}

// ── Overlay (level complete / game over / win) ────────────────────────────────
void Game::drawOverlay() {
    // Semi-transparent dark overlay
    sf::RectangleShape overlay({ static_cast<float>(WIN_W), static_cast<float>(WIN_H) });
    overlay.setFillColor(sf::Color(0, 0, 0, 170));
    window.draw(overlay);

    // Central bordered box
    sf::RectangleShape box({ 300.f, 160.f });
    box.setOrigin({ 150.f, 80.f });
    box.setPosition({ WIN_W / 2.f, WIN_H / 2.f });
    box.setFillColor(sf::Color::Black);
    box.setOutlineColor(sf::Color::White);
    box.setOutlineThickness(2.f);
    window.draw(box);

    // State-specific icons / shapes
    float cx = WIN_W / 2.f, cy = WIN_H / 2.f;

    if (state == GameState::LevelComplete) {
        // Three white diamonds in a row = "success"
        for (int i = -1; i <= 1; ++i) {
            sf::ConvexShape d(4);
            float dx = cx + i * 30.f, dy = cy - 30.f;
            d.setPoint(0, { dx, dy - 12.f });
            d.setPoint(1, { dx + 12.f, dy });
            d.setPoint(2, { dx, dy + 12.f });
            d.setPoint(3, { dx - 12.f, dy });
            d.setFillColor(sf::Color::White);
            window.draw(d);
        }
        // Two small dots below = "SPACE to continue"
        for (float blink : { 0.f, 1.f }) {
            sf::RectangleShape hint({ 60.f, 6.f });
            hint.setOrigin({ 30.f, 3.f });
            hint.setPosition({ cx, cy + 40.f + blink * 12.f });
            hint.setFillColor(sf::Color(180, 180, 180));
            window.draw(hint);
        }
    } else if (state == GameState::GameOver) {
        // Two crossed lines = "X"
        for (int i = 0; i < 2; ++i) {
            sf::RectangleShape cross({ 60.f, 6.f });
            cross.setOrigin({ 30.f, 3.f });
            cross.setPosition({ cx, cy - 20.f });
            cross.setRotation(sf::degrees(i == 0 ? 45.f : -45.f));
            cross.setFillColor(sf::Color::White);
            window.draw(cross);
        }
        // Hint bar
        sf::RectangleShape hint({ 80.f, 6.f });
        hint.setOrigin({ 40.f, 3.f });
        hint.setPosition({ cx, cy + 40.f });
        hint.setFillColor(sf::Color(140, 140, 140));
        window.draw(hint);
    } else if (state == GameState::Win) {
        // Star-like shape = "victory"
        for (int i = 0; i < 4; ++i) {
            sf::RectangleShape ray({ 50.f, 5.f });
            ray.setOrigin({ 25.f, 2.5f });
            ray.setPosition({ cx, cy - 20.f });
            ray.setRotation(sf::degrees(i * 45.f));
            ray.setFillColor(sf::Color::White);
            window.draw(ray);
        }
        sf::CircleShape centre(8.f);
        centre.setOrigin({ 8.f, 8.f });
        centre.setPosition({ cx, cy - 20.f });
        centre.setFillColor(sf::Color::White);
        window.draw(centre);

        sf::RectangleShape hint({ 80.f, 6.f });
        hint.setOrigin({ 40.f, 3.f });
        hint.setPosition({ cx, cy + 40.f });
        hint.setFillColor(sf::Color(140, 140, 140));
        window.draw(hint);
    }
}


void Game::draw() {
    drawBackground();
    level.draw(window, gameTime);
    player.draw(window, gameTime);
    drawHUD();
    if (state != GameState::Playing) drawOverlay();
    window.display();
}
