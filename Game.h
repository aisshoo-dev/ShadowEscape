#pragma once
#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Level.h"


enum class GameState { Playing, LevelComplete, GameOver, Win };

// 
// Demonstrates: Encapsulation, Class composition
class Game {
public:
    Game();
    void run();

private:
    // Core
    sf::RenderWindow  window;
    sf::Clock         clock;
    float             gameTime;
    GameState         state;
    float             stateTimer;   // Timer for screen transitions

    // Objects
    Player            player;
    Level             level;

    
    void handleEvents();
    void update(float dt);
    void checkCollisions();
    void draw();

    
    void drawBackground();
    void drawHUD();
    void drawOverlay();  // Level-complete / game-over / win overlays

    
    bool rectsOverlap(sf::FloatRect a, sf::FloatRect b) const;
    void restart();

    static constexpr unsigned int WIN_W = 800;
    static constexpr unsigned int WIN_H = 600;
};
