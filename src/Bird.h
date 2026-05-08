#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;

class Bird {
private:
    Sprite   m_sprite;
    Texture  m_texture;
    float    m_velocity  = 0.f;
    float    m_gravity   = 1200.f;
    float    m_flapForce = -480.f;
    float    m_rotation  = 0.f;

public:
    Bird(float startX, float startY);

    void flap();
    void update(float dt);
    void reset(float startX, float startY);

    FloatRect getPosition() const;
    Sprite&   getShape();
};