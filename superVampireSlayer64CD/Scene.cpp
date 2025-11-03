#include "Scene.h"

Scene::Scene(GameEngine *a_pGame) : m_pGame(a_pGame) 
{

}

Scene::Scene()
{

}

void Scene::registerAction(int a_nInputKey, const std::string & a_strActionName) 
{
    m_mapActions[a_nInputKey] = a_strActionName;
}


size_t Scene::width()
{
    return m_pGame->window().getSize().x;
}

size_t Scene::height()
{
   return m_pGame->window().getSize().y;
}

void Scene::drawLine(const VectorPP &a_vP1, const VectorPP &a_vP2) 
{
    sf::VertexArray line(sf::LinesStrip, 2);

    line[0].position = sf::Vector2f(a_vP1.x, a_vP1.y);
    line[1].position = sf::Vector2f(a_vP2.x, a_vP2.y);

    this->m_pGame->window().draw(line);
}

const ActionMap &Scene::getActionMap() const { return m_mapActions; }

bool Scene::hasEnded() const { return m_bHasEnded; }

size_t Scene::currentFrame() const { return m_nCurrentFrame; }

void Scene::setPaused(bool paused) { m_bIsPaused = paused; }

void Scene::simulate(const size_t frames) {}
