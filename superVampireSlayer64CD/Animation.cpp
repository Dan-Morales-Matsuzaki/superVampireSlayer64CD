#include "Animation.h"
#include <cmath>

Animation::Animation() {}

Animation::Animation(const std::string & a_strName, const sf::Texture & a_texture)
    : Animation(a_strName, a_texture, 1, 0)
{

}

Animation::Animation(const std::string & name, const sf::Texture &t,
                     size_t frameCount, size_t speed, bool a_bLoop)
    :   m_name(name)
      , m_sprite(t)
      , m_frameCount(frameCount)
      , m_frameCurrent(0)
      , m_nSpeed(speed)
      , m_bLoop(a_bLoop)
      , m_nTimer(0)
{
    m_vSize = VectorPP((float)t.getSize().x / frameCount, (float)t.getSize().y);
    m_sprite.setOrigin(m_vSize.x / 2.0f, m_vSize.y / 2.0f);
    m_sprite.setTextureRect(sf::IntRect(std::floor(m_frameCurrent) * m_vSize.x, 0,
                                        m_vSize.x, m_vSize.y));
}

// updates the animation to show the next frame, depending on its speed
// animation loops when it reaches the end
void Animation::update()
{
    // add the speed variable to the current frame  // WRONG

    if (hasEnded() && !m_bLoop) return;

    m_nTimer++;
    // If new time for a new frame
    if (m_nTimer % m_nSpeed == 0)
    {
        m_frameCurrent = (m_frameCurrent + 1) % m_frameCount;
        m_sprite.setTextureRect(sf::IntRect(std::floor(m_frameCurrent) * m_vSize.x, 0, m_vSize.x, m_vSize.y));
    }
}

const VectorPP &Animation::getSize() const
{
    return m_vSize;
}

const std::string & Animation::getName() const
{
    return m_name;
}



sf::Sprite &Animation::getSprite()
{
    return m_sprite;
}

bool Animation::hasEnded() const 
{
    return (m_frameCount - 1 <= m_frameCurrent);
}

