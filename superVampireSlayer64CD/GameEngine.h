#pragma once

#include "Assets.h"
#include "Common.h"
#include "Scene.h"
#include <memory>

class Scene;

typedef std::map<std::string, Scene *> SceneMap;

class GameEngine
{
protected:

  sf::RenderWindow  m_window;
  Assets            m_assets;
  std::string       m_strCurrentScene ;
  SceneMap          m_mapScenes;
  size_t            m_nCurrentFrame = 0;
  bool              m_bIsRunning = true;

  void init(const std::string & a_strPath);
  void update();

  void sysUserInput();

  Scene * currentScene();

public:
  GameEngine(const std::string & a_strPath);
  ~GameEngine();

  void changeScene(const std::string & a_strSceneName,
                   Scene * a_pScene,
                   bool a_bEndCurrentScene = false);

  void quit();
  void run();

  sf::RenderWindow &window();
  const Assets &getAssets() const;
  bool isRunning();

  Scene * getScene(const std::string& a_strScene);
  size_t getCurrentFrame();
};
