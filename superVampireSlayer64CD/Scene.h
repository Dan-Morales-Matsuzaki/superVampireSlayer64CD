#pragma once

#include "Action.h"
#include "EntityManager.h"
#include "GameEngine.h"
#include <memory>


class GameEngine;

typedef std::map<int, std::string> ActionMap;

class Scene
{

    protected:

        GameEngine *  m_pGame = nullptr;
        EntityManager m_entityManager;
        ActionMap     m_mapActions;
        bool          m_bIsPaused = false;
        bool          m_bHasEnded = false;
        size_t        m_nCurrentFrame = 0;

        virtual void onEnd() = 0;
        void setPaused(bool paused);

    public:
        Scene();
        Scene(GameEngine *a_pGame);

        void simulate(const size_t a_nFrames);
        void registerAction(int a_nInputKey, const std::string &a_strActionName);

        size_t width();
        size_t height();
        size_t currentFrame() const;
        virtual void sysDoAction(const Action &action) = 0;
        virtual void update() = 0;
        bool hasEnded() const;
        const ActionMap &getActionMap() const;
        void drawLine(const VectorPP & a_vP1, const VectorPP & a_vP2);
};
