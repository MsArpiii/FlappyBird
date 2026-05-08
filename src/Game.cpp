#include "Game.h"
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <cmath>

Game::Game()
    : m_window(VideoMode(800, 600), "Flappy!!!", Style::Default | Style::Resize)
{
    m_window.setFramerateLimit(60);
    srand(static_cast<unsigned>(time(0)));

    m_gameView = View(FloatRect(0, 0, m_width, m_height));

    m_font.loadFromFile("assets/font/game.ttf");

    // Background
    m_sky.setSize(Vector2f(m_width, m_height - 80));
    m_sky.setFillColor(Color(135, 206, 235));

    m_ground.setSize(Vector2f(m_width, 80));
    m_ground.setPosition(0, m_height - 80);
    m_ground.setFillColor(Color(222, 184, 135));

    // HUD
    m_scoreText.setFont(m_font);
    m_scoreText.setCharacterSize(28);
    m_scoreText.setFillColor(Color::White);
    m_scoreText.setOutlineColor(Color::Black);
    m_scoreText.setOutlineThickness(2);
    m_scoreText.setPosition(20, 20);

    m_highScoreText.setFont(m_font);
    m_highScoreText.setCharacterSize(28);
    m_highScoreText.setFillColor(Color::Yellow);
    m_highScoreText.setOutlineColor(Color::Black);
    m_highScoreText.setOutlineThickness(2);
    m_highScoreText.setPosition(480, 20);

    m_messageText.setFont(m_font);
    m_messageText.setCharacterSize(30);
    m_messageText.setFillColor(Color::White);
    m_messageText.setOutlineColor(Color::Black);
    m_messageText.setOutlineThickness(2);

    // Audio
    if (m_flapBuf.loadFromFile("assets/sound/flap.wav"))
        m_flapSound.setBuffer(m_flapBuf);
    if (m_collisionBuf.loadFromFile("assets/sound/collision.wav"))
        m_collisionSound.setBuffer(m_collisionBuf);
    if (m_scoreBuf.loadFromFile("assets/sound/score.wav"))
        m_scoreSound.setBuffer(m_scoreBuf);
    if (m_bgMusic.openFromFile("assets/sound/background.wav")) {
        m_bgMusic.setLoop(true);
        m_bgMusic.setVolume(35);
    }

    loadHighScore();
    restartGame();
}

void Game::restartGame() {
    m_score = 0;
    m_pipes.clear();
    m_passed.clear();

    switch (m_difficulty) {
        case Difficulty::EASY:
            m_gapSize       = 220.f;
            m_pipeSpeed     = 160.f;
            m_spawnInterval = 2.5f;
            m_oscillation   = 0.f;
            break;
        case Difficulty::MEDIUM:
            m_gapSize       = 175.f;
            m_pipeSpeed     = 210.f;
            m_spawnInterval = 2.0f;
            m_oscillation   = 0.f;
            break;
        case Difficulty::HARD:
            m_gapSize       = 140.f;
            m_pipeSpeed     = 270.f;
            m_spawnInterval = 1.6f;
            m_oscillation   = 60.f;
            break;
    }

    m_bird = std::make_unique<Bird>(m_width * 0.25f, m_height / 2);
    m_clock.restart();
    m_spawnClock.restart();
}

void Game::spawnPipe() {
    float minGapY = 80.f;
    float maxGapY = m_height - 80.f - m_gapSize;
    float gapY    = minGapY + static_cast<float>(rand()) /
                    RAND_MAX * (maxGapY - minGapY);

    m_pipes.push_back(std::make_unique<Pipe>(
        m_width + 10, gapY, m_gapSize,
        m_pipeSpeed, m_width, m_height - 80,
        m_oscillation
    ));
    m_passed.push_back(false);
}

void Game::checkCollisions() {
    FloatRect birdBounds = m_bird->getPosition();
    // Shrink hitbox for fairness
    birdBounds.left   += 6;
    birdBounds.top    += 6;
    birdBounds.width  -= 12;
    birdBounds.height -= 12;

    // Ground & ceiling
    if (birdBounds.top <= 0 ||
        birdBounds.top + birdBounds.height >= m_height - 80) {
        m_collisionSound.play();
        m_bgMusic.stop();
        saveHighScore();
        m_state = GameState::GAMEOVER;
        return;
    }

    // Pipes
    for (auto& pipe : m_pipes) {
        if (birdBounds.intersects(pipe->getTopBounds()) ||
            birdBounds.intersects(pipe->getBottomBounds())) {
            m_collisionSound.play();
            m_bgMusic.stop();
            saveHighScore();
            m_state = GameState::GAMEOVER;
            return;
        }
    }
}

void Game::updateScore() {
    float birdX = m_bird->getPosition().left;
    for (size_t i = 0; i < m_pipes.size(); i++) {
        if (!m_passed[i] && m_pipes[i]->hasPassed(birdX)) {
            m_passed[i] = true;
            m_score++;
            m_scoreSound.play();
            if (m_score > m_highScore)
                m_highScore = m_score;
        }
    }
}

void Game::applyLetterbox() {
    float windowW   = m_window.getSize().x;
    float windowH   = m_window.getSize().y;
    float gameAspect = m_width / m_height;
    float winAspect  = windowW / windowH;

    FloatRect viewport;
    if (winAspect > gameAspect) {
        float ratio = gameAspect / winAspect;
        viewport = FloatRect((1.f - ratio) / 2.f, 0.f, ratio, 1.f);
    } else {
        float ratio = winAspect / gameAspect;
        viewport = FloatRect(0.f, (1.f - ratio) / 2.f, 1.f, ratio);
    }
    m_gameView.setViewport(viewport);
    m_window.setView(m_gameView);
}

void Game::loadHighScore() {
    std::ifstream file("assets/highscore.txt");
    if (file.is_open())
        file >> m_highScore;
}

void Game::saveHighScore() {
    std::ofstream file("assets/highscore.txt");
    if (file.is_open())
        file << m_highScore;
}

void Game::processEvents() {
    Event event;
    while (m_window.pollEvent(event)) {
        if (event.type == Event::Closed)
            m_window.close();

        if (event.type == Event::Resized)
            applyLetterbox();

        if (event.type == Event::KeyPressed) {
            if (m_state == GameState::MENU) {
                if (event.key.code == Keyboard::Num1)
                    { m_difficulty = Difficulty::EASY;   restartGame(); m_state = GameState::PLAYING; m_bgMusic.play(); }
                if (event.key.code == Keyboard::Num2)
                    { m_difficulty = Difficulty::MEDIUM; restartGame(); m_state = GameState::PLAYING; m_bgMusic.play(); }
                if (event.key.code == Keyboard::Num3)
                    { m_difficulty = Difficulty::HARD;   restartGame(); m_state = GameState::PLAYING; m_bgMusic.play(); }
            }
            else if (m_state == GameState::PLAYING) {
                if (event.key.code == Keyboard::Space) {
                    m_bird->flap();
                    m_flapSound.play();
                }
                if (event.key.code == Keyboard::P)
                    m_state = GameState::PAUSED;
                if (event.key.code == Keyboard::Escape)
                    m_window.close();
            }
            else if (m_state == GameState::PAUSED) {
                if (event.key.code == Keyboard::P)
                    m_state = GameState::PLAYING;
                if (event.key.code == Keyboard::Space) {
                    m_bird->flap();
                    m_flapSound.play();
                }
            }
            else if (m_state == GameState::GAMEOVER) {
                if (event.key.code == Keyboard::R)
                    { restartGame(); m_state = GameState::PLAYING; m_bgMusic.play(); }
                if (event.key.code == Keyboard::M)
                    m_state = GameState::MENU;
            }
        }
    }
}

void Game::update(float dt) {
    if (m_state != GameState::PLAYING) return;

    m_bird->update(dt);

    if (m_spawnClock.getElapsedTime().asSeconds() >= m_spawnInterval) {
        spawnPipe();
        m_spawnClock.restart();
    }

    for (auto& pipe : m_pipes) pipe->update(dt);

    // Remove off-screen pipes
    for (size_t i = 0; i < m_pipes.size(); ) {
        if (m_pipes[i]->isOffScreen()) {
            m_pipes.erase(m_pipes.begin() + i);
            m_passed.erase(m_passed.begin() + i);
        } else i++;
    }

    updateScore();
    checkCollisions();

    // Update HUD
    m_scoreText.setString("SCORE: " + std::to_string(m_score));
    m_highScoreText.setString("BEST: " + std::to_string(m_highScore));
}

void Game::drawMenu() {
    m_window.clear(Color(135, 206, 235));

    auto center = [&](Text& t, float y) {
        FloatRect r = t.getLocalBounds();
        t.setOrigin(r.left + r.width / 2, r.top + r.height / 2);
        t.setPosition(m_width / 2, y);
    };

    Text title("FLAPPY BIRD!!!", m_font, 40);
    title.setFillColor(Color::Yellow);
    title.setOutlineColor(Color::Black);
    title.setOutlineThickness(3);
    center(title, 150);

    Text sub("Select Difficulty:", m_font, 22);
    sub.setFillColor(Color::White);
    center(sub, 270);

    Text e("[1] EASY",   m_font, 24); e.setFillColor(Color::Green);  center(e,   330);
    Text m("[2] MEDIUM", m_font, 24); m.setFillColor(Color::Yellow); center(m,   390);
    Text h("[3] HARD",   m_font, 24); h.setFillColor(Color::Red);    center(h,   450);

    Text best("Best: " + std::to_string(m_highScore), m_font, 20);
    best.setFillColor(Color::White);
    center(best, 520);

    m_window.draw(title);
    m_window.draw(sub);
    m_window.draw(e);
    m_window.draw(m);
    m_window.draw(h);
    m_window.draw(best);
}

void Game::drawGameOver() {
    RectangleShape overlay(Vector2f(m_width, m_height));
    overlay.setFillColor(Color(0, 0, 0, 160));
    m_window.draw(overlay);

    auto center = [&](Text& t, float y) {
        FloatRect r = t.getLocalBounds();
        t.setOrigin(r.left + r.width / 2, r.top + r.height / 2);
        t.setPosition(m_width / 2, y);
    };

    Text go("GAME OVER", m_font, 40);
    go.setFillColor(Color::Red);
    go.setOutlineColor(Color::Black);
    go.setOutlineThickness(3);
    center(go, 220);

    Text sc("Score: " + std::to_string(m_score), m_font, 28);
    sc.setFillColor(Color::White);
    center(sc, 290);

    Text hs("Best:  " + std::to_string(m_highScore), m_font, 28);
    hs.setFillColor(Color::Yellow);
    center(hs, 340);

    Text hint("[R] Restart   [M] Menu", m_font, 20);
    hint.setFillColor(Color::White);
    center(hint, 420);

    m_window.draw(go);
    m_window.draw(sc);
    m_window.draw(hs);
    m_window.draw(hint);
}

void Game::drawPaused() {
    RectangleShape overlay(Vector2f(m_width, m_height));
    overlay.setFillColor(Color(0, 0, 0, 140));
    m_window.draw(overlay);

    auto center = [&](Text& t, float y) {
        FloatRect r = t.getLocalBounds();
        t.setOrigin(r.left + r.width / 2, r.top + r.height / 2);
        t.setPosition(m_width / 2, y);
    };

    Text p("PAUSED", m_font, 40);
    p.setFillColor(Color::Cyan);
    center(p, m_height / 2 - 40);

    Text resume("[P] Resume   [Space] Flap", m_font, 20);
    resume.setFillColor(Color::White);
    center(resume, m_height / 2 + 30);

    m_window.draw(p);
    m_window.draw(resume);
}

void Game::drawHUD() {
    m_window.draw(m_scoreText);
    m_window.draw(m_highScoreText);
}

void Game::render() {
    applyLetterbox();

    if (m_state == GameState::MENU) {
        drawMenu();
        m_window.display();
        return;
    }

    m_window.clear();
    m_window.draw(m_sky);
    m_window.draw(m_ground);

    for (auto& pipe : m_pipes) pipe->draw(m_window);

    m_window.draw(m_bird->getShape());
    drawHUD();

    if (m_state == GameState::PAUSED)   drawPaused();
    if (m_state == GameState::GAMEOVER) drawGameOver();

    m_window.display();
}

void Game::run() {
    while (m_window.isOpen()) {
        float dt = m_clock.restart().asSeconds();
        processEvents();
        update(dt);
        render();
    }
}