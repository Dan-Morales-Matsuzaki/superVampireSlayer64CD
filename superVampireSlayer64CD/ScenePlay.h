#pragma once
#include "Common.h"
#include "Physics.h"
#include "Scene.h"
#include <tgmath.h>

class ScenePlay : public Scene
{
  struct PlayerConfig 
  {
    float X, Y, BBOX_WIDTH, BBOX_HEIGHT, SPEED_X, SPEED_Y, SPEED_MAX, GRAVITY;
    std::string WEAPON;
  };


    protected:

        Entity * m_player;
        std::string             m_strLevelPath;
        PlayerConfig            m_playerConfig;
        bool                    m_bDrawTextures = true;
        bool                    m_bDrawCollision = false;
        bool                    m_bDrawGrid = false;
        const VectorPP          m_vGridSize = {64, 64};
        sf::Text                m_gridText;
        Physics                 m_physics;

        VectorPP                m_vMousePos;
        sf::CircleShape         m_mouseShape;

        void init(const std::string &a_strLevelPath);

        void loadLevel(const std::string &a_strFilePath);
        void createPlayer();
        void update();
        void onEnd();

        void createBullet(const Entity * a_pEntity);
        
        VectorPP gridToMidPixel(float a_fGridX, float a_fGridY, Entity * a_pEntity);
        VectorPP windowToWorld(const VectorPP& a_vWorldPos) const;

        void sysMovement();
        void sysLifespan();
        void sysCollision();
        void sysDoAction(const Action &a_action) ;
        void sysAnimation();
        void sysRender();
        void sysDragAndDrop();

        bool isInside(const VectorPP& a_vPos, Entity* a_pEntity);

    public:
    ScenePlay(GameEngine *a_pGame, const std::string &a_strLevelPath);
};
