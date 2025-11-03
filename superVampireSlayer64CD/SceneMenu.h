#pragma once

#include "Common.h"
#include "ScenePlay.h"
#include <deque>
#include <map>
#include <memory>

#include "EntityManager.h"

class SceneMenu : public Scene
{

    protected:
        std::string              m_strTitle;
        std::vector<std::string> m_vecMenuStrings;
        std::vector<std::string> m_vecLevelPaths;
        sf::Text                 m_menuText;
        size_t                   m_nSelectedMenuIndex = 0;

        void init();
        void update();
        void onEnd();
        void sysDoAction(const Action &a_action);

    public:
        SceneMenu(GameEngine *a_pGame);
        void sysUserInput();
        void sysRender();
};
