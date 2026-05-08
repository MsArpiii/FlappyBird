#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;

class Pipe {
private:
    Sprite  m_topSprite;
    Sprite  m_bottomSprite;
    Texture m_texture;
    float   m_speed;
    float   m_windowWidth;

    // For hard mode vertical oscillation
    float   m_oscillationAmplitude = 0.f;
    float   m_oscillationSpeed     = 2.f;
    float   m_oscillationTimer     = 0.f;
    float   m_baseY                = 0.f;

public:
    Pipe(float startX, float gapY, float gapSize,
         float speed, float windowWidth, float windowHeight,
         float oscillation = 0.f);

    void update(float dt);
    bool isOffScreen() const;
    bool hasPassed(float birdX) const;

    FloatRect getTopBounds()    const;
    FloatRect getBottomBounds() const;

    void draw(RenderWindow& window);

    float getX() const {
        return m_topSprite.getPosition().x;
    }
};