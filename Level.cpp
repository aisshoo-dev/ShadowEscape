#include "Level.h"
#include <cmath>

Level::Level() : currentLevel(0) {
    load(1);
}

void Level::load(int levelNum) {
    currentLevel = levelNum;
    platforms.clear();
    enemies.clear();
    collectibles.clear();

    switch (levelNum) {
        case 1: loadLevel1(); break;
        case 2: loadLevel2(); break;
        case 3: loadLevel3(); break;
        case 4: loadLevel4(); break;
        case 5: loadLevel5(); break;
        default: loadLevel1(); break;
    }
}

void Level::nextLevel() {
    if (currentLevel < 5) load(currentLevel + 1);
}

void Level::loadLevel1() {
    name = "The Awakening";
    playerStart = { 60.f, GROUND_Y - 52.f };

    platforms = {
        Platform(0.f,   GROUND_Y, 800.f, 100.f),   // Ground
        Platform(100.f, 380.f, 90.f, 15.f),
        Platform(260.f, 330.f, 90.f, 15.f),
        Platform(420.f, 280.f, 90.f, 15.f),
        Platform(580.f, 230.f, 90.f, 15.f),
    };
    enemies = {
        Enemy(220.f, GROUND_Y - 14.f, EnemyType::Spiker,  80.f),
        Enemy(460.f, GROUND_Y - 14.f, EnemyType::Spiker,  80.f),
        Enemy(640.f, GROUND_Y - 14.f, EnemyType::Spiker,  80.f),
    };
    collectibles = {
        Collectible(138.f, 360.f), Collectible(298.f, 310.f),
        Collectible(458.f, 260.f), Collectible(618.f, 210.f),
    };
    exitZone    = sf::FloatRect({ 730.f, 447.f }, { 40.f, 53.f });
}


void Level::loadLevel2() {
    name = "Bounce Chamber";
    playerStart = { 60.f, GROUND_Y - 52.f };

    platforms = {
        Platform(0.f,   GROUND_Y, 800.f, 100.f),
        Platform(50.f,  400.f, 100.f, 15.f),
        Platform(200.f, 350.f, 100.f, 15.f),
        Platform(350.f, 300.f, 100.f, 15.f),
        Platform(500.f, 350.f, 100.f, 15.f),
        Platform(650.f, 400.f, 100.f, 15.f),
    };
    enemies = {
        Enemy(300.f, 260.f, EnemyType::Bouncer, 70.f),
        Enemy(500.f, 260.f, EnemyType::Bouncer, 70.f),
    };
    collectibles = {
        Collectible( 92.f, 380.f), Collectible(242.f, 330.f),
        Collectible(392.f, 280.f), Collectible(542.f, 330.f),
        Collectible(692.f, 380.f),
    };
    exitZone = sf::FloatRect({ 730.f, 300.f }, { 40.f, 60.f });
}


void Level::loadLevel3() {
    name = "Aerial Assault";
    playerStart = { 60.f, GROUND_Y - 52.f };

    platforms = {
        Platform(0.f,   GROUND_Y, 800.f, 100.f),
        Platform( 80.f, 420.f, 70.f, 15.f),
        Platform(200.f, 375.f, 70.f, 15.f),
        Platform(320.f, 330.f, 70.f, 15.f),
        Platform(440.f, 285.f, 70.f, 15.f),
        Platform(560.f, 240.f, 70.f, 15.f),
        Platform(680.f, 195.f, 70.f, 15.f),
    };
    enemies = {
        Enemy(120.f, 200.f, EnemyType::Flyer, 90.f),
        Enemy(400.f, 180.f, EnemyType::Flyer, 90.f),
        Enemy(650.f, 220.f, EnemyType::Flyer, 90.f),
    };
    collectibles = {
        Collectible(108.f, 400.f), Collectible(228.f, 355.f),
        Collectible(348.f, 310.f), Collectible(468.f, 265.f),
        Collectible(588.f, 220.f), Collectible(708.f, 175.f),
    };
    exitZone = sf::FloatRect({ 730.f, 142.f }, { 40.f, 53.f });
}

void Level::loadLevel4() {
    name = "Shadow Gate";
    playerStart = { 60.f, GROUND_Y - 52.f };

    platforms = {
        Platform(0.f,   GROUND_Y, 800.f, 100.f),
        Platform( 30.f, 400.f,  90.f, 15.f),
        Platform(170.f, 360.f,  90.f, 15.f),
        Platform(310.f, 310.f,  90.f, 15.f),
        // Shadow barrier wall — must use shadow mode to pass
        Platform(432.f, 200.f,  18.f, 300.f, PlatformType::ShadowBarrier),
        Platform(480.f, 360.f,  90.f, 15.f),
        Platform(610.f, 300.f,  90.f, 15.f),
        Platform(680.f, 220.f,  90.f, 15.f),
    };
    enemies = {
        Enemy(150.f, GROUND_Y - 16.f, EnemyType::Shooter, 60.f),
        Enemy(520.f, GROUND_Y - 16.f, EnemyType::Shooter, 60.f),
        Enemy(200.f, 340.f,            EnemyType::Speeder, 180.f),
        Enemy(600.f, 280.f,            EnemyType::Speeder, 180.f),
    };
    collectibles = {
        Collectible( 65.f, 380.f), Collectible(205.f, 340.f),
        Collectible(345.f, 290.f), Collectible(515.f, 340.f),
        Collectible(645.f, 280.f), Collectible(715.f, 200.f),
    };
    exitZone = sf::FloatRect({ 730.f, 167.f }, { 40.f, 53.f });
}

void Level::loadLevel5() {
    name = "Final Chaos";
    playerStart = { 60.f, GROUND_Y - 52.f };

    platforms = {
        Platform(0.f,   GROUND_Y, 800.f, 100.f),
        Platform( 40.f, 420.f,  80.f, 15.f),
        Platform(160.f, 380.f,  80.f, 15.f),
        Platform(280.f, 340.f,  80.f, 15.f),
        Platform(390.f, 180.f,  18.f, 320.f, PlatformType::ShadowBarrier),
        Platform(420.f, 340.f,  80.f, 15.f),
        Platform(540.f, 300.f,  80.f, 15.f),
        Platform(660.f, 255.f,  80.f, 15.f),
        Platform(680.f, 380.f,  80.f, 15.f),
    };
    enemies = {
        Enemy(100.f, GROUND_Y - 14.f, EnemyType::Spiker,   100.f),
        Enemy(250.f, 360.f,            EnemyType::Bouncer,   80.f),
        Enemy(160.f, 200.f,            EnemyType::Flyer,    110.f),
        Enemy(300.f, GROUND_Y - 16.f, EnemyType::Shooter,   70.f),
        Enemy(600.f, 280.f,            EnemyType::Speeder,  200.f),
        Enemy(700.f, GROUND_Y - 14.f, EnemyType::Spiker,   100.f),
    };
    collectibles = {
        Collectible( 72.f, 400.f), Collectible(192.f, 360.f),
        Collectible(312.f, 320.f), Collectible(452.f, 320.f),
        Collectible(572.f, 280.f), Collectible(692.f, 235.f),
    };
    exitZone = sf::FloatRect({ 730.f, 447.f }, { 40.f, 53.f });
}


void Level::update(float dt) {
    for (auto& e : collectibles) e.update(dt);
}

int Level::getTotalGems() const {
    return static_cast<int>(collectibles.size());
}

int Level::getCollectedGems() const {
    int n = 0;
    for (const auto& c : collectibles) if (c.isCollected()) ++n;
    return n;
}

// exit portal
void Level::drawExit(sf::RenderWindow& window, float gameTime) const {
    float pulse = 0.55f + 0.45f * std::sin(gameTime * 4.f);
    auto  alpha = static_cast<std::uint8_t>(255.f * pulse);

    
    sf::RectangleShape portal({ exitZone.size.x, exitZone.size.y });
    portal.setPosition({ exitZone.position.x, exitZone.position.y });
    portal.setFillColor(sf::Color(255, 255, 255, static_cast<std::uint8_t>(40.f * pulse)));
    portal.setOutlineColor(sf::Color(255, 255, 255, alpha));
    portal.setOutlineThickness(2.f);
    window.draw(portal);

    float cx = exitZone.position.x + exitZone.size.x / 2.f;
    float cy = exitZone.position.y + exitZone.size.y / 2.f;
    for (int i = 0; i < 2; ++i) {
        sf::RectangleShape bar(i == 0 ? sf::Vector2f{ 16.f, 4.f } : sf::Vector2f{ 4.f, 16.f });
        bar.setOrigin({ bar.getSize().x / 2.f, bar.getSize().y / 2.f });
        bar.setPosition({ cx, cy });
        bar.setFillColor(sf::Color(255, 255, 255, alpha));
        window.draw(bar);
    }
}

void Level::draw(sf::RenderWindow& window, float gameTime) const {
    for (const auto& p : platforms)    p.draw(window, gameTime);
    drawExit(window, gameTime);
    for (const auto& c : collectibles) c.draw(window, gameTime);
    for (const auto& e : enemies)      e.draw(window, gameTime);
}
