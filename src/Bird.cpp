#include "Bird.h"
#include <algorithm>

Bird::Bird(float startX, float startY) {
    m_texture.loadFromFile("assets/graphics/Bird.png");
    m_sprite.setTexture(m_texture);

    auto bounds = m_sprite.getLocalBounds();
    m_sprite.setOrigin(bounds.width / 2, bounds.height / 2);

    float targetW = 50.f, targetH = 40.f;
    m_sprite.setScale(targetW / bounds.width, targetH / bounds.height);
    m_sprite.setPosition(startX, startY);
}

void Bird::flap() {
    m_velocity = m_flapForce;
}

void Bird::update(float dt) {
    m_velocity += m_gravity * dt;
    m_sprite.move(0, m_velocity * dt);

    // Tilt bird based on velocity
    m_rotation = std::clamp(m_velocity * 0.05f, -30.f, 90.f);
    m_sprite.setRotation(m_rotation);
}

void Bird::reset(float startX, float startY) {
    m_velocity = 0.f;
    m_rotation = 0.f;
    m_sprite.setPosition(startX, startY);
    m_sprite.setRotation(0.f);
}

FloatRect Bird::getPosition() const {
    return m_sprite.getGlobalBounds();
}

Sprite& Bird::getShape() {
    return m_sprite;
}