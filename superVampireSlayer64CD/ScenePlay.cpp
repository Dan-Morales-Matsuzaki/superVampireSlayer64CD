#include "ScenePlay.h"
#include "Physics.h"
#include "Assets.h"
#include "GameEngine.h"
#include "Components.h"
#include "Action.h"
#include "SceneMenu.h"

#include <iostream>
#include <optional>

ScenePlay::ScenePlay(GameEngine* gameEngine, const std::string& a_strLevelPath)
    : Scene(gameEngine), m_strLevelPath(a_strLevelPath)
{
    init(m_strLevelPath);
}

void ScenePlay::init(const std::string& a_strLevelPath)
{
    registerAction(sf::Keyboard::P, "PAUSE");
    registerAction(sf::Keyboard::Escape, "QUIT");
    registerAction(sf::Keyboard::Q, "QUIT");
    registerAction(sf::Keyboard::T, "TOGGLE_TEXTURE");
    registerAction(sf::Keyboard::C, "TOGGLE_COLLISION");
    registerAction(sf::Keyboard::G, "TOGGLE_GRID");
    registerAction(sf::Keyboard::A, "LEFT");
    registerAction(sf::Keyboard::Left, "LEFT");
    registerAction(sf::Keyboard::D, "RIGHT");
    registerAction(sf::Keyboard::Right, "RIGHT");
    registerAction(sf::Keyboard::W, "JUMP");
    registerAction(sf::Keyboard::Up, "JUMP");
    registerAction(sf::Keyboard::Space, "SHOOT");

    m_gridText.setCharacterSize(12);
    m_gridText.setFont(m_pGame->getAssets().getFont("Numbers"));
    loadLevel(a_strLevelPath);
}

VectorPP ScenePlay::gridToMidPixel(float gridX, float gridY, Entity* a_pEntity)
{   
    int X = m_vGridSize.x * gridX + (a_pEntity->getComponent<CompAnimation>().animation.getSize().x / 2);
    int Y = m_pGame->window().getSize().y - (m_vGridSize.y * gridY) - (a_pEntity->getComponent<CompAnimation>().animation.getSize().y / 2);

    return VectorPP(X, Y);
}

VectorPP ScenePlay::windowToWorld(const VectorPP& a_vWorldPos) const
{
    sf::View view = m_pGame->window().getView();

    float fWorldX = view.getCenter().x - (m_pGame->window().getSize().x / 2);
    float fWorldY = view.getCenter().y - (m_pGame->window().getSize().y / 2);
    
    return VectorPP(a_vWorldPos.x + fWorldX, a_vWorldPos.y + fWorldY);
}

void ScenePlay::loadLevel(const std::string& a_strFilePath)
{
    //  Reset the entity manager every time we load a level
    m_entityManager = EntityManager();


    std::ifstream level_config(a_strFilePath);
    std::string str_temp, file_name;
    
    while (std::getline(level_config, str_temp))
    {
        if (str_temp.empty() || (str_temp[0] == '/' && str_temp[1] == '/'))
        {
            continue;
        }
        std::stringstream line_stream(str_temp);
        std::string type;
        line_stream >> type;

        if (type == "Player")
        {
            std::cout << "player exists\n";
            line_stream
                >> m_playerConfig.X
                >> m_playerConfig.Y
                >> m_playerConfig.BBOX_WIDTH
                >> m_playerConfig.BBOX_HEIGHT
                >> m_playerConfig.SPEED_X
                >> m_playerConfig.SPEED_Y
                >> m_playerConfig.SPEED_MAX
                >> m_playerConfig.GRAVITY
                >> m_playerConfig.WEAPON;
        }
        else if (type == "Tile")
        {
            std::cout << "One new tile\n";
            std::string tileName;
            float gridX = 0.0f, gridY = 0.0f;

            line_stream
                >> tileName
                >> gridX
                >> gridY;
            
            Entity* newTile = m_entityManager.addEntity("tile");
            newTile->addComponents<CompAnimation>(m_pGame->getAssets().getAnimation(tileName), true);
            newTile->addComponents<CompTransform>(gridToMidPixel(gridX, gridY, newTile)); 
            newTile->addComponents<CompBoundingBox>(m_pGame->getAssets().getAnimation(tileName).getSize());
            //newTile->addComponents<CompDraggable>(); //UNCOMMMENT WHEN NEED DRAGGING
        }
        else if (type == "Dec")
        {
            std::cout << "new decoration\n";
            std::string decName;
            float gridX, gridY;

            line_stream
                >> decName
                >> gridX
                >> gridY;

            Entity* newDec = m_entityManager.addEntity("dec");

            newDec->addComponents<CompAnimation>(m_pGame->getAssets().getAnimation(decName), true);
            newDec->addComponents<CompTransform>(gridToMidPixel(gridX, gridY, newDec));
            //newDec->addComponents<CompDraggable>();   //UNCOMMMENT WHEN NEED DRAGGING
        }
    }
    
    createPlayer();

  // NOTE : THIS IS INCREDIBLY IMPORTANT PLEASE READ THIS EXAMPLE
  //        Components are now returned as reference rather than pointers
  //        if you do not specify a reference variable type, it will COPY the
  //        component. 
  //        Here is an example:
  //
  //        Bad code
  //        --------
  //        This will COPY the transform into the variable 'transform1' - it's INCORRECT.
  //        Any changes you make to transform1 will not be changed inside the entity.
  //        CompTransform transform1 = entity->get<CompTransform>();
  //
  //        Good code
  //        ---------      
  //        This will REFERENCE the transform with the variable 'transform2' - it's CORRECT 
  //        Now any changes you make to transform2 will be changed inside the entity.
  //        CompTransform & transform2 = entity->get<CompTransform>();
}

void ScenePlay::createPlayer()
{
    m_player = m_entityManager.addEntity("player");
    m_player->addComponents<CompAnimation>();
    m_player->addComponents<CompTransform>(gridToMidPixel(m_playerConfig.X, m_playerConfig.Y, m_player));
    m_player->addComponents<CompBoundingBox>(VectorPP(m_playerConfig.BBOX_WIDTH, m_playerConfig.BBOX_HEIGHT));
    m_player->addComponents<CompGravity>(m_playerConfig.GRAVITY);
    m_player->addComponents<CompInput>();

    m_player->addComponents<CompState>(STANDING);
}

void ScenePlay::createBullet(const Entity* a_pEntity)
{
    Entity* bullet = m_entityManager.addEntity("bullet");
    
    bullet->addComponents<CompTransform>(VectorPP(
        a_pEntity->getComponent<CompTransform>().vPosition.x, 
        a_pEntity->getComponent<CompTransform>().vPosition.y));
    if (a_pEntity->getComponent<CompTransform>().vScale.x >= 0)
    {
        bullet->getComponent<CompTransform>().vVelocity = VectorPP(15, 0);
    }
    else
    {
        bullet->getComponent<CompTransform>().vVelocity = VectorPP(-15, 0);
    }
    bullet->addComponents<CompAnimation>(m_pGame->getAssets().getAnimation("ElfBullet"), true);
    bullet->addComponents<CompBoundingBox>(m_pGame->getAssets().getAnimation("ElfBullet").getSize());
   
}


void ScenePlay::update()
{
    m_entityManager.update();

    if (!m_bIsPaused) 
    {
        sysMovement();
        sysLifespan();
        sysCollision();
    }
    sysAnimation();
    sysRender();
    sysDragAndDrop();
}

void ScenePlay::sysMovement()
{
    // grab components
    CompTransform& playerTransform = m_player->getComponent<CompTransform>();
    CompInput& playerInput = m_player->getComponent<CompInput>();
    // reset x velocity
    m_player->getComponent<CompTransform>().vVelocity.x = 0;
    // handle input
    if (playerInput.left && !playerInput.right)
    { 
        playerTransform.vVelocity.x = -1 * m_playerConfig.SPEED_X;
        playerTransform.vScale.x = -1;
    }
    else if (playerInput.right && !playerInput.left)
    { 
        playerTransform.vVelocity.x = m_playerConfig.SPEED_X;
        playerTransform.vScale.x = 1;
    }
    if (playerInput.up && playerInput.canJump)
    {
        playerTransform.vVelocity.y = -1 * m_playerConfig.SPEED_Y;
    }
    else if (!playerInput.up && playerTransform.vVelocity.y < 0)
    {
        playerTransform.vVelocity.y = 0;
    }
    // move player
    playerTransform.vPrevPos = playerTransform.vPosition;
    playerTransform.vPosition += playerTransform.vVelocity;
    // apply gravity
    playerTransform.vVelocity.y += m_player->getComponent<CompGravity>().fGravity;

    if (playerTransform.vVelocity.y > m_playerConfig.SPEED_MAX)
        playerTransform.vVelocity.y = m_playerConfig.SPEED_MAX;

    // move bullet
    for (auto& bullet : m_entityManager.getEntities("bullet"))
    {
        CompTransform& bulletTransform = bullet->getComponent<CompTransform>();
        bulletTransform.vPrevPos = bulletTransform.vPosition;
        bulletTransform.vPosition += bulletTransform.vVelocity;
    }
}

void ScenePlay::sysLifespan()
{
    for (Entity* entity : m_entityManager.getEntities())
    {
        if (entity->hasComponent<CompLifeSpan>())
        {
            if (m_pGame->getCurrentFrame() - entity->getComponent<CompLifeSpan>().nFrameCreated >= entity->getComponent<CompLifeSpan>().nDuration)
            {
                entity->destroy();
            }
        }
    }
}

void ScenePlay::sysCollision()
{    
    CompInput & input = m_player->getComponent<CompInput>();
    // PLAYER COLLISION
    input.canJump = false;
    for (auto& tile : m_entityManager.getEntities("tile"))
    {
        VectorPP tilePos = tile->getComponent<CompTransform>().vPosition;
        // needed for GetPreviousOverlap
        tile->getComponent<CompTransform>().vPrevPos = tilePos;

        VectorPP currentOv = m_physics.GetOverlap(m_player, tile);
        VectorPP previousOv = m_physics.GetPreviousOverlap(m_player, tile);
        
        float compx = m_player->getComponent<CompTransform>().vPosition.x - tile->getComponent<CompTransform>().vPosition.x;
        float compy = m_player->getComponent<CompTransform>().vPosition.y - tile->getComponent<CompTransform>().vPosition.y;
        VectorPP distance = VectorPP(compx, compy);

        if (currentOv.x > 0 && currentOv.y > 0) //if collision exists
        {
            if (previousOv.x > 0 && previousOv.y == 0)
            {
                if (distance.y < 0)
                {// player hit top of tile
                    m_player->getComponent<CompTransform>().vPosition.y -= currentOv.y;
                    m_player->getComponent<CompTransform>().vVelocity.y = 0;
                    input.canJump = true;
                }
                else
                {// player hit bottom of tile
                    m_player->getComponent<CompTransform>().vPosition.y += currentOv.y;
                    m_player->getComponent<CompTransform>().vVelocity.y = 0;

                    if (tile->getComponent<CompAnimation>().animation.getName() == "BoxTreasure")
                    {
                        std::cout << "Hit Box" << std::endl;
                        //animation
                        Entity* m_coin = m_entityManager.addEntity("coin");
                        m_coin->addComponents<CompTransform>(VectorPP(tilePos.x, tilePos.y - 64));
                        m_coin->addComponents<CompAnimation>(m_pGame->getAssets().getAnimation("CoinSpin"), true);
                        m_coin->addComponents<CompLifeSpan>(30, m_pGame->getCurrentFrame());
                        //temp lifespan entity with the coinspin animation
                        tile->addComponents<CompAnimation>(m_pGame->getAssets().getAnimation("BoxCoin"), true);
                    }
                }
            }
            else if (previousOv.y >= 0 && previousOv.x == 0)
            {
                if (distance.x > 0)
                {// player hit left of tile
                    m_player->getComponent<CompTransform>().vPosition.x += currentOv.x;
                }
                else
                {// player hit right of tile
                    m_player->getComponent<CompTransform>().vPosition.x -= currentOv.x;
                }
            }
        }
    }

    // BULLET COLLISIONS
    for (auto& bullet : m_entityManager.getEntities("bullet"))
    {
        for (auto& tile : m_entityManager.getEntities("tile"))
        {
            VectorPP overlap = m_physics.GetOverlap(bullet, tile); //copied value at instance of overlap
            // Break box w/ explosion
            if (tile->getComponent<CompAnimation>().animation.getName() == "Box" && overlap.x > 0 && overlap.y > 0 && bullet->isActive())
            {
                //EXPLOSION
                Entity* explosion = m_entityManager.addEntity("explosion");
                explosion->addComponents<CompTransform>(VectorPP(tile->getComponent<CompTransform>().vPosition.x, tile->getComponent<CompTransform>().vPosition.y));
                explosion->addComponents<CompAnimation>(bullet->addComponents<CompAnimation>(m_pGame->getAssets().getAnimation("Explosion"), false));

                tile->destroy();
                bullet->destroy();
            }
            // Bullet any other tile
            if(overlap.x > 0 && overlap.y > 0 && bullet->isActive())
            {
                bullet->destroy();
            }
        }
    }

    // UPDATE PLAYER COMPSTATE
    CompState& currentState = m_player->getComponent<CompState>();
        // shooting > jumping > (standing || running)
    if (input.shoot && !input.canShoot)                                 { currentState = SHOOTING; }
    else if (input.up)                                                  { currentState.state = JUMPING; }
    else if (m_player->getComponent<CompTransform>().vVelocity.x != 0)  { currentState = RUNNING; }
    else                                                                { currentState.state = STANDING; }
    
    
    // Player fallen off the map
    if (m_player->getComponent<CompTransform>().vPosition.y > m_pGame->window().getSize().y)
    {
        m_player->destroy();

        sf::View view = m_pGame->window().getView();
        view.setCenter(m_pGame->window().getSize().x / 2, m_pGame->window().getSize().y / 2);
        m_pGame->window().setView(view);

        createPlayer();
    }
    // Don't let the player walk off the left side of the map.
    if (m_player->getComponent<CompTransform>().vPosition.x < m_player->getComponent<CompBoundingBox>().vHalfSize.x)
    {
        m_player->getComponent<CompTransform>().vPosition.x = m_player->getComponent<CompBoundingBox>().vHalfSize.x;
    }
}

void ScenePlay::sysDoAction(const Action& a_action)
{
    if (a_action.getType() == "START")
    {
             if (a_action.getName() == "TOGGLE_TEXTURE")    { m_bDrawTextures = !m_bDrawTextures; }
        else if (a_action.getName() == "TOGGLE_COLLISION")  { m_bDrawCollision = !m_bDrawCollision; }
        else if (a_action.getName() == "TOGGLE_GRID")       { m_bDrawGrid = !m_bDrawGrid; }
        else if (a_action.getName() == "PAUSE")             { setPaused(!m_bIsPaused); }
        else if (a_action.getName() == "QUIT")              { onEnd(); }
        else if (a_action.getName() == "LEFT")              { m_player->getComponent<CompInput>().left = true; }
        else if (a_action.getName() == "RIGHT")             { m_player->getComponent<CompInput>().right = true; }
        else if (a_action.getName() == "JUMP")              { m_player->getComponent<CompInput>().up = true; }
        else if (a_action.getName() == "SHOOT")             
        {
                 m_player->getComponent<CompInput>().shoot = true;
                 if (m_player->getComponent<CompInput>().canShoot == true)
                 {
                    createBullet(m_player);
                 }
                 m_player->getComponent<CompInput>().canShoot = false;
        }
        
        //Mouse related activities
        else if (a_action.getName() == "LEFT_CLICK")        
        { 
            VectorPP vWorldPos = windowToWorld(a_action.getPos());
            
            for(Entity* pEntity : m_entityManager.getEntities())
            {
                if (isInside(vWorldPos, pEntity))
                {
                    pEntity->getComponent<CompDraggable>().dragging = !pEntity->getComponent<CompDraggable>().dragging;
                }
            }
        }
        else if (a_action.getName() == "MOUSE_MOVE")        
        { 
            m_vMousePos = a_action.getPos();
            m_mouseShape.setPosition(m_vMousePos.x, m_vMousePos.y); 
        }   
    }
    else if (a_action.getType() == "END")
    {
             if (a_action.getName() == "LEFT")              { m_player->getComponent<CompInput>().left = false;}
        else if (a_action.getName() == "RIGHT")             { m_player->getComponent<CompInput>().right = false; }
        else if (a_action.getName() == "JUMP")              { m_player->getComponent<CompInput>().up = false; }
        else if (a_action.getName() == "SHOOT")             { m_player->getComponent<CompInput>().canShoot = true; m_player->getComponent<CompInput>().shoot = false; }
    }
}


void ScenePlay::sysAnimation()
{
    // Update Player Animation from state
    CompState & s=m_player->getComponent<CompState>();
    std::string elf_animation_name;
    switch(s.state){
        case STANDING:
            elf_animation_name="ElfStand";
            break;
        case JUMPING:
            elf_animation_name="ElfJump";
            break;
        case RUNNING:
            elf_animation_name="ElfRun";
            break;
        case SHOOTING:
            elf_animation_name="ElfFire";
    }
    if (m_player->getComponent<CompAnimation>().animation.getName() != elf_animation_name)
    {
        m_player->addComponents<CompAnimation>(m_pGame->getAssets().getAnimation(elf_animation_name), true);
    }
    // Animate entities
    for(auto & e:m_entityManager.getEntities()){
        if(!e->hasComponent<CompAnimation>()){
            return;
        }
        CompAnimation & compAnim = e->getComponent<CompAnimation>();
        // Destroy if finished and no repeat
        if (!compAnim.bRepeat && compAnim.animation.hasEnded())
        {
            e->destroy();
        }
        compAnim.animation.update();
    }
}

void ScenePlay::onEnd()
{
    // Back to menu
    m_pGame->changeScene("MENU", m_pGame->getScene("MENU"));
    // Reset view
    sf::View view = m_pGame->window().getView();
    view.setCenter(m_pGame->window().getSize().x /2, m_pGame->window().getSize().y /2);
    m_pGame->window().setView(view);
}

void ScenePlay::sysRender()
{
    // Color the background darker, so you know that the game is paused
    if (!m_bIsPaused)   { m_pGame->window().clear(sf::Color(100, 100, 255)); }
    else                { m_pGame->window().clear(sf::Color(50, 50, 150)); }

    // Set the viewport of the window to be centered on the player if its far enough right
    VectorPP & pPos = m_player->getComponent<CompTransform>().vPosition;
    float windowCenterX = std::max(m_pGame->window().getSize().x / 2.0f, pPos.x);
    sf::View view = m_pGame->window().getView();
    view.setCenter(windowCenterX, m_pGame->window().getSize().y - view.getCenter().y);
    m_pGame->window().setView(view);

    // Draw all Entity textures / animations
    if (m_bDrawTextures)
    {
        for (Entity * entity : m_entityManager.getEntities())
        {
            CompTransform & transform = entity->getComponent<CompTransform>();
            if (entity->hasComponent<CompAnimation>())
            {
                Animation & animation = entity->getComponent<CompAnimation>().animation;
                animation.getSprite().setRotation(transform.fAngle);
                animation.getSprite().setPosition(transform.vPosition.x, transform.vPosition.y);
                animation.getSprite().setScale(transform.vScale.x, transform.vScale.y);
                m_pGame->window().draw(animation.getSprite());
            }
        }
    }

    // Draw all Entity collision bounding boxes with a rectangle-shape
    if (m_bDrawCollision)
    {
        for (Entity * entity : m_entityManager.getEntities())
        {
            if (entity->hasComponent<CompBoundingBox>())
            {
                CompBoundingBox & box = entity->getComponent<CompBoundingBox>();
                CompTransform & transform = entity->getComponent<CompTransform>();
                sf::RectangleShape rect;
                rect.setSize(sf::Vector2f(box.vSize.x - 1, box.vSize.y - 1));
                rect.setOrigin(sf::Vector2f(box.vSize.x / 2, box.vSize.y / 2));
                rect.setPosition(transform.vPosition.x, transform.vPosition.y);
                rect.setFillColor(sf::Color(0, 0, 0, 0));
                rect.setOutlineColor(sf::Color(255, 255, 255, 255));
                rect.setOutlineThickness(1);
                m_pGame->window().draw(rect);
            }
        }
    }

    // Draw the grid so that students can easily debug
    if (m_bDrawGrid)
    {
        float leftX = m_pGame->window().getView().getCenter().x - width() / 2;
        float rightX = leftX + width() + m_vGridSize.x;
        float nextGridX = leftX - ((int)leftX % (int)m_vGridSize.x);

        for (float x = nextGridX; x < rightX; x += m_vGridSize.x)
        {
            drawLine(VectorPP(x, 0), VectorPP(x, height()));
        }

        for (float y = 0; y < height(); y += m_vGridSize.y)
        {
            drawLine(VectorPP(leftX, height() - y), VectorPP(rightX, height() - y));

            for (float x = nextGridX; x < rightX; x += m_vGridSize.x)
            {
                std::string xCell = std::to_string((int)x / (int)m_vGridSize.x);
                std::string yCell = std::to_string((int)y / (int)m_vGridSize.y);
                m_gridText.setString("(" + xCell + "," + yCell + ")");
                m_gridText.setPosition(x + 3, height() - y - m_vGridSize.y + 2);
                m_pGame->window().draw(m_gridText);
            }
        }
    }

    m_mouseShape.setFillColor(sf::Color(255, 0, 0));
    m_mouseShape.setRadius(4);
    m_mouseShape.setOrigin(2, 2);

    VectorPP vWorldPos = windowToWorld(m_vMousePos);
    m_mouseShape.setPosition(vWorldPos.x, vWorldPos.y);
    //m_pGame->window().draw(m_mouseShape); //UNCOMMMENT WHEN NEED DRAGGING

    m_pGame->window().display();
}

void ScenePlay::sysDragAndDrop()
{
    for (Entity* pEntity : m_entityManager.getEntities())
    {
        if (pEntity->hasComponent<CompDraggable>() && pEntity->getComponent<CompDraggable>().dragging)
        {
            VectorPP vWorldPos = windowToWorld(m_vMousePos);

            float newX = std::floor(vWorldPos.x / m_vGridSize.x);
            float newY = std::floor((m_pGame->window().getSize().y - vWorldPos.y) / m_vGridSize.y);
            vWorldPos.x = m_vGridSize.x * newX + 32;
            vWorldPos.y = m_pGame->window().getSize().y - (m_vGridSize.y * newY) - 32;

            pEntity->getComponent<CompTransform>().vPosition = vWorldPos;
        }
    }
}

bool ScenePlay::isInside(const VectorPP& a_vPos, Entity* a_pEntity)
{
    VectorPP vEntityPos = a_pEntity->getComponent<CompTransform>().vPosition;
    VectorPP vSize = a_pEntity->getComponent<CompAnimation>().animation.getSize();

    float dx = fabs(a_vPos.x - vEntityPos.x);
    float dy = fabs(a_vPos.y - vEntityPos.y);
    
    return ((dx <= vSize.x / 2) && (dy <= vSize.y / 2));
}
