#pragma once

#include "VectorPP.h"

#include <vector>
#include <SFML/Graphics.hpp>

typedef size_t Frame;

class Animation 
{
  sf::Sprite     m_sprite;
  Frame          m_frameCount = 1;      // Total number of frames of animation
  Frame          m_frameCurrent = 0;    // The current frame of animation being played
  size_t         m_nSpeed = 0;          // The speed to play this animation
  size_t         m_nTimer = 0;          // ADDED, the number of game frames this animation has existed
  VectorPP       m_vSize = {1, 1};      // vSize of the animation frame
  std::string m_name = "none";
  bool           m_bLoop;

  public:
  Animation();
  Animation(const std::string & a_strName, const sf::Texture & a_texture);
  Animation(const std::string & name, const sf::Texture &t, size_t frameCount,
            size_t speed, bool a_bLoop = true);

  void update();
  bool hasEnded() const;
  const std::string & getName() const;
  const VectorPP &getSize() const;
  sf::Sprite &getSprite();
};
