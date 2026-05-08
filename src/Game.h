#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <memory>
#include <fstream>
#include "Bird.h"
#include "Pipe.h"

using namespace sf;

enum class Difficulty { EASY, MEDIUM, HARD };
enum class GameState  { MENU, PLAYING, PAUSED, GAMEOVER };

class Game {
private:
    RenderWindow m_window;
    View         m_gameView;
    float        m_width  = 800.f;
    float        m_height = 600.f;

    // Game objects
    std::unique_ptr<Bird>              m_bird;
    std::vector<std::unique_ptr<Pipe>> m_pipes;

    // Timing
    Clock m_clock;
    Clock m_spawnClock;

    // State
    GameState  m_state      = GameState::MENU;
    Difficulty m_difficulty = Difficulty::MEDIUM;

    // Score
    int m_score     = 0;
    int m_highScore = 0;
    std::vector<bool> m_passed; // track which pipes scored

    // Difficulty settings
    float m_gapSize       = 200.f;
    float m_pipeSpeed     = 200.f;
    float m_spawnInterval = 2.2f;
    float m_oscillation   = 0.f;

    // Background
    RectangleShape m_sky;
    RectangleShape m_ground;

    // HUD
    Font m_font;
    Text m_scoreText;
    Text m_highScoreText;
    Text m_messageText;

    // Audio
    SoundBuffer m_flapBuf, m_collisionBuf, m_scoreBuf;
    Sound       m_flapSound, m_collisionSound, m_scoreSound;
    Music       m_bgMusic;

    // Methods
    void processEvents();
    void update(float dt);
    void render();

    void spawnPipe();
    void checkCollisions();
    void updateScore();
    void applyLetterbox();

    void drawMenu();
    void drawGameOver();
    void drawPaused();
    void drawHUD();

    void restartGame();
    void loadHighScore();
    void saveHighScore();

public:
    Game();
    void run();
};