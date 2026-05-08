#include <cmath>
#include "Pipe.h"
#include <cmath>

Pipe::Pipe(float startX, float gapY, float gapSize,
           float speed, float windowWidth, float windowHeight,
           float oscillation)
    : m_speed(speed), m_windowWidth(windowWidth),
      m_oscillationAmplitude(oscillation), m_baseY(gapY)
{
    m_texture.loadFromFile("assets/graphics/Pipes.png");

    float pipeW = 70.f;
    auto  bounds = m_texture.getSize();

    // Top pipe — flipped upside down
    m_topSprite.setTexture(m_texture);
    m_topSprite.setScale(pipeW / bounds.x, 1.f);
    float topH = gapY;
    m_topSprite.setTextureRect(IntRect(0, 0, bounds.x, bounds.y));
    m_topSprite.setScale(pipeW / bounds.x,
                         topH  / static_cast<float>(bounds.y));
    m_topSprite.setPosition(startX, 0);

    // Bottom pipe
    m_bottomSprite.setTexture(m_texture);
    float bottomY = gapY + gapSize;
    float bottomH = windowHeight - bottomY;
    m_bottomSprite.setScale(pipeW / bounds.x,
                            bottomH / static_cast<float>(bounds.y));
    m_bottomSprite.setPosition(startX, bottomY);
}

void Pipe::update(float dt) {
    m_oscillationTimer += dt;

    float offsetY = 0.f;
    if (m_oscillationAmplitude > 0.f) {
        offsetY = m_oscillationAmplitude *
                  std::sin(m_oscillationTimer * m_oscillationSpeed);
    }

    m_topSprite.move(-m_speed * dt, 0);
    m_bottomSprite.move(-m_speed * dt, 0);

    if (m_oscillationAmplitude > 0.f) {
        float topH    = m_baseY + offsetY;
        float bottomY = topH + (m_bottomSprite.getPosition().y -
                        m_topSprite.getPosition().y -
                        m_topSprite.getGlobalBounds().height);
        auto bounds   = m_texture.getSize();
        float pipeW   = 70.f;

        m_topSprite.setScale(pipeW / bounds.x,
                             topH / static_cast<float>(bounds.y));
        m_bottomSprite.setPosition(m_bottomSprite.getPosition().x,
                                   m_baseY + offsetY +
                                   m_bottomSprite.getGlobalBounds().height);
    }
}

bool Pipe::isOffScreen() const {
    return m_topSprite.getPosition().x + 70.f < 0;
}

bool Pipe::hasPassed(float birdX) const {
    return m_topSprite.getPosition().x + 70.f < birdX;
}

FloatRect Pipe::getTopBounds() const {
    return m_topSprite.getGlobalBounds();
}

FloatRect Pipe::getBottomBounds() const {
    return m_bottomSprite.getGlobalBounds();
}

void Pipe::draw(RenderWindow& window) {
    window.draw(m_topSprite);
    window.draw(m_bottomSprite);
}