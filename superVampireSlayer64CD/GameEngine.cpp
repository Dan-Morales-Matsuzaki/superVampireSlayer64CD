#include "GameEngine.h"
#include "Assets.h"
#include "ScenePlay.h"
#include "SceneMenu.h"

#include <iostream>

GameEngine::GameEngine(const std::string &a_strPath)
{
    init(a_strPath);
}

GameEngine::~GameEngine()
{
    // Iterate through all map scenes and release them
    auto iter = m_mapScenes.begin();
    while (iter != m_mapScenes.end()) 
    {
        // Access key using iter->first
        // Access value using iter->second
        delete iter->second;
        iter->second = nullptr;

        // Increment the iterator
        iter++;
    }

}

void GameEngine::init(const std::string &a_strPath)
{
  m_assets.loadFromFile(a_strPath);

  m_window.create(sf::VideoMode(1080, 810), "Game 3");
  m_window.setFramerateLimit(60);
  m_strCurrentScene = "MENU";
  changeScene("MENU", new SceneMenu((this)));
}

Scene * GameEngine::currentScene()
{
  return m_mapScenes[m_strCurrentScene];
}

bool GameEngine::isRunning()
{
    return m_bIsRunning && window().isOpen();
}

Scene * GameEngine::getScene(const std::string& scene)
{
    return m_mapScenes[scene];
}

size_t GameEngine::getCurrentFrame()
{
    return m_nCurrentFrame;
}

sf::RenderWindow &GameEngine::window()
{
    return m_window;
}

void GameEngine::run()
{
    while (isRunning())
    {
        update();
    }
}

void GameEngine::sysUserInput()
{
    sf::Event event{};

    while (m_window.pollEvent(event))
    {
        if (event.type == sf::Event::Closed)
        {
            quit();
        }

        if (event.type == sf::Event::KeyPressed)
        {
            if (event.key.code == sf::Keyboard::X)
            {
                sf::Texture texture;
                texture.create(m_window.getSize().x, m_window.getSize().y);
                texture.update(m_window);

                if (texture.copyToImage().saveToFile("include/screenshots/test.png"))
                {
                    std::cout << "screenshot saved to "
                        << "include/screenshots/test.png" << std::endl;
                }
            }
        }

        if (event.type == sf::Event::KeyPressed || event.type == sf::Event::KeyReleased)
        {
            // If the current scene does not have an action associated with this key,
            // skip the event
            if (currentScene()->getActionMap().find(event.key.code) == currentScene()->getActionMap().end())
            {
                continue;
            }

            // Determine start or end action - whether it was press or release
            const std::string actionType = (event.type == sf::Event::KeyPressed ? "START" : "END");

            // Look up the action and send the action to the scene
            currentScene()->sysDoAction(Action(currentScene()->getActionMap().at(event.key.code), actionType));
        }

        sf::Vector2i tempPos = sf::Mouse::getPosition(m_window);
        VectorPP vMousePos(tempPos.x, tempPos.y);
        if (event.type == sf::Event::MouseButtonPressed)
        {
            switch (event.mouseButton.button)
            {
                case sf::Mouse::Left: { currentScene()->sysDoAction(Action("LEFT_CLICK", "START", vMousePos)); break; }
                case sf::Mouse::Middle: { currentScene()->sysDoAction(Action("MIDDLE_CLICK", "START", vMousePos)); break; }
                case sf::Mouse::Right: { currentScene()->sysDoAction(Action("RIGHT_CLICK", "START", vMousePos)); break; }
                default:    break;
            }
        }
        if (event.type == sf::Event::MouseButtonReleased)
        {
            switch (event.mouseButton.button)
            {
            case sf::Mouse::Left: { currentScene()->sysDoAction(Action("LEFT_CLICK", "END", vMousePos)); break; }
            case sf::Mouse::Middle: { currentScene()->sysDoAction(Action("MIDDLE_CLICK", "END", vMousePos)); break; }
            case sf::Mouse::Right: { currentScene()->sysDoAction(Action("RIGHT_CLICK", "END", vMousePos)); break; }
            default:    break;
            }
        }
        if (event.type == sf::Event::MouseMoved)
        {
            currentScene()->sysDoAction(Action("MOUSE_MOVE", "START", VectorPP(event.mouseMove.x, event.mouseMove.y)));
        }
    }
}

void GameEngine::changeScene(const std::string & a_strSceneName, Scene * a_pScene,
                             bool a_bEndCurrentScene)
{
    std::string strTempName = m_strCurrentScene;
    m_strCurrentScene = a_strSceneName;

    if(a_pScene)
    {
        m_mapScenes[a_strSceneName] = a_pScene;
    }
    else
    {
        if(m_mapScenes.find(a_strSceneName) == m_mapScenes.end())
        {
            std::cerr << "Warning: scene does not exist: " << a_strSceneName << std::endl;
            return;
        }
    }

    if(a_bEndCurrentScene)
    {
        ////m_mapScenes.erase(m_mapScenes.find(m_strCurrentScene));
        m_mapScenes.erase(m_mapScenes.find(strTempName));
    }
}

const Assets &GameEngine::getAssets() const
{
    return m_assets;
}

void GameEngine::quit()
{
    m_bIsRunning = false;
}


void GameEngine::update()
{
    sysUserInput();
    m_mapScenes.at(m_strCurrentScene)->update();
    m_nCurrentFrame++;
}
