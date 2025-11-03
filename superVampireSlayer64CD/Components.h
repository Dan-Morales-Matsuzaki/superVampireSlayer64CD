#pragma once

#include "Animation.h"
#include "Assets.h"


class Components {
  public:
     bool has = false;
};

class CompTransform : public Components
{
  public:
      VectorPP vPosition      = {0.0, 0.0};
      VectorPP vPrevPos  = {0.0, 0.0};
      VectorPP vScale    = {1.0, 1.0};
      VectorPP vVelocity = {0.0, 0.0};
      float fAngle   = 0;
      float fJumpY   = 0;

      CompTransform() {}
      CompTransform(const VectorPP &a_vPosition)
          : vPosition(a_vPosition) {}
      CompTransform(const VectorPP &a_vPosition, const VectorPP &a_vVelocity, const VectorPP &a_vScale, float a_fAngle)
          : vPosition(a_vPosition), vPrevPos(a_vPosition), vVelocity(a_vVelocity), vScale(a_vScale), fAngle(a_fAngle) {}
};

class CompLifeSpan : public Components
{
  public:
      int nDuration = 0;
      int nFrameCreated = 0;

      CompLifeSpan() {}
      CompLifeSpan(int a_nDuration, int a_nFrameCreated) : nDuration(a_nDuration) , nFrameCreated(a_nFrameCreated) {}
};


class CompInput : public Components
{
  public:
      bool up = false;
      bool down = false;
      bool left = false;
      bool right = false;
      bool shoot = false;
      bool canShoot = true;
      bool canJump = true;
      CompInput() {}
};


class CompBoundingBox : public Components
{
  public:
      VectorPP vSize = {0.0, 0.0};
      VectorPP vHalfSize;

      CompBoundingBox() {}
      CompBoundingBox(const VectorPP &a_vSize)
          : vSize(a_vSize), vHalfSize(a_vSize.x / 2, a_vSize.y / 2) {}
};

class CompAnimation : public Components
{
  public:
      Animation animation;
      bool bRepeat;
      CompAnimation() {}

      CompAnimation(const Animation &a_animation, bool a_bRepeat)
          : animation(a_animation), bRepeat(a_bRepeat) {}
};

class CompGravity : public Components
{
  public:
      float fGravity = 0;
      CompGravity() {}
      CompGravity(float a_fGravity) : fGravity(a_fGravity){}
};


enum EntityState
{
    STANDING = 0,
    RUNNING,
    JUMPING,
    SHOOTING
};

class CompState : public Components
{
  public:
      EntityState state = EntityState::JUMPING;
      CompState() {}
      CompState(EntityState a_state) : state(a_state) {}
};

class CompDraggable : public Components
{
public:

    bool dragging = false;
    CompDraggable() {}
};