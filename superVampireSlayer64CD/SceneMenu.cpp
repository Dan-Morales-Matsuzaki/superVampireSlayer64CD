#include "SceneMenu.h"
#include "Assets.h"
#include "Components.h"
#include "GameEngine.h"
#include "ScenePlay.h"
#include "Action.h"
#include "Common.h"
#include <SFML/Window/Keyboard.hpp>

SceneMenu::SceneMenu(GameEngine *game)
    : Scene(game)
{
    init();
}

void SceneMenu::init() 
{
    registerAction(sf::Keyboard::W, "UP");
    registerAction(sf::Keyboard::Up, "UP");
    registerAction(sf::Keyboard::S, "DOWN");
    registerAction(sf::Keyboard::Down, "DOWN");
    registerAction(sf::Keyboard::Enter, "PLAY");
    registerAction(sf::Keyboard::Escape, "QUIT");
    m_strTitle = "Game 3";
    m_vecMenuStrings.push_back("Level  1");
    m_vecMenuStrings.push_back("Level  2");
    m_vecMenuStrings.push_back("Level  3");

    m_vecLevelPaths.push_back("Assets/Levels/level1.txt");
    m_vecLevelPaths.push_back("Assets/Levels/level2.txt");
    m_vecLevelPaths.push_back("Assets/Levels/level3.txt");

    m_menuText.setFont(m_pGame->getAssets().getFont("Audiowide"));
    m_menuText.setCharacterSize(64);
}

void SceneMenu::update()
{
    sysUserInput();
    m_entityManager.update();
    sysRender();
}

void SceneMenu::sysUserInput()
{
    sf::Event event{};
    while (m_pGame->window().pollEvent(event))
    {

        if (event.type == sf::Event::Closed)
        {
            m_pGame->quit();
        }
        // this event is triggered when a key is pressed
        if (event.type == sf::Event::KeyPressed)
        {
            switch (event.key.code)
            {
                case sf::Keyboard::Escape:
                    {
                        m_pGame->quit();
                        break;
                }
                case sf::Keyboard::W:
                {
                    if (m_nSelectedMenuIndex > 0)
                    {
                        m_nSelectedMenuIndex--;
                    }
                    else
                    {
                        m_nSelectedMenuIndex = m_vecMenuStrings.size() - 1;
                    }
                    break;
                }
                case sf::Keyboard::S:
                {
                    m_nSelectedMenuIndex = (m_nSelectedMenuIndex + 1) % m_vecMenuStrings.size();
                    break;
                }
                case sf::Keyboard::D:
                {
                    m_pGame->changeScene("PLAY",
                        new ScenePlay(m_pGame, m_vecLevelPaths.at(m_nSelectedMenuIndex)));
                    break;
                }
                default:
                {
                    break;
                }
            }
        }
    }
}

void SceneMenu::sysRender() 
{
    m_pGame->window().clear(sf::Color(100, 27, 0));
    // Drawing the game title in the top-left of the screen
    m_menuText.setString(m_strTitle);
    m_menuText.setCharacterSize(32);
    m_menuText.setFillColor(sf::Color::Black);
    m_menuText.setPosition(sf::Vector2f(m_pGame->window().getSize().x / 2 -
                                            m_menuText.getCharacterSize() * 3,
                                        10));
    m_pGame->window().draw(m_menuText);

    // Draw all the menu options
    for (size_t i = 0; i < m_vecMenuStrings.size(); i++) 
    {
        m_menuText.setString(m_vecMenuStrings.at(i));
        m_menuText.setFillColor(i == m_nSelectedMenuIndex ? sf::Color::White
                                                            : sf::Color::Black);
        m_menuText.setPosition(sf::Vector2f(m_pGame->window().getSize().x / 2 -
                                                m_menuText.getCharacterSize() * 2,
                                                250 + i * 72));
        m_pGame->window().draw(m_menuText);
    }

    m_menuText.setString(
        "Left :  A        S :  Down        Up : W        Enter : Play");
    m_menuText.setFillColor(sf::Color::Black);
    m_menuText.setCharacterSize(12);
    m_menuText.setPosition(
        sf::Vector2f(m_menuText.getCharacterSize(),
                    height() - m_menuText.getCharacterSize() * 2));

    m_pGame->window().draw(m_menuText);

    m_pGame->window().display();
}

void SceneMenu::onEnd()
{
    m_pGame->window().close();
}

void SceneMenu::sysDoAction(const Action &action)
{
    if(action.getType() == "START")
    {
        if(action.getName() == "UP")
        {
            if (m_nSelectedMenuIndex > 0) 
            {
                m_nSelectedMenuIndex--;
            }
            else 
            {
                m_nSelectedMenuIndex = m_vecMenuStrings.size() - 1;
            }
        }
        else  if (action.getName() == "DOWN")
        {
            m_nSelectedMenuIndex = (m_nSelectedMenuIndex + 1) % m_vecMenuStrings.size();
        }
        else if (action.getName() == "PLAY")
        {
            m_pGame->changeScene("PLAY", new ScenePlay(m_pGame, m_vecLevelPaths[m_nSelectedMenuIndex]));
        }
        else if (action.getName() == "QUIT")
        {
            onEnd();
        }
    }
}
