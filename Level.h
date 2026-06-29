#pragma once
#include "Platform.h"
#include "Enemy.h"
#include "Collectible.h"
#include <vector>
#include <string>
#include <SFML/Graphics.hpp>

class Level {
public:
    Level();

    void load(int levelNum);
    void nextLevel();
    void update(float dt);
    void draw(sf::RenderWindow& window, float gameTime) const;

    
    std::vector<Platform>&     getPlatforms()    { return platforms; }
    std::vector<Enemy>&        getEnemies()      { return enemies; }
    std::vector<Collectible>&  getCollectibles() { return collectibles; }
    sf::FloatRect              getExitZone()     const { return exitZone; }
    sf::Vector2f               getPlayerStart()  const { return playerStart; }
    int                        getCurrentLevel() const { return currentLevel; }
    std::string                getName()         const { return name; }
    int                        getTotalGems()    const;
    int                        getCollectedGems() const;

private:
    int                       currentLevel;
    std::string               name;
    std::vector<Platform>     platforms;
    std::vector<Enemy>        enemies;
    std::vector<Collectible>  collectibles;
    sf::FloatRect             exitZone;
    sf::Vector2f              playerStart;

    void loadLevel1();
    void loadLevel2();
    void loadLevel3();
    void loadLevel4();
    void loadLevel5();

    void drawExit(sf::RenderWindow& window, float gameTime) const;

    static constexpr float GROUND_Y = 500.f;
};
