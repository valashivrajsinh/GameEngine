#include "Game.h"
#include<SFML/Window.hpp>
#include<SFML/System.hpp>
#include<iostream>
#include<fstream>
#include<math.h>
#include<bits/stdc++.h>
using namespace std;
Game::Game(const string & config):m_text(m_font,"",30)
{
    init("config.txt");
}

void Game:: init(const string & path)
{
    //  read in config file
    //use the premade struct
    ifstream fin(path);
    if(fin.is_open())
    {
        string temp;
        fin  >> temp >> m_playerConfig.SR >> m_playerConfig.CR>>m_playerConfig.FR>>m_playerConfig.FG >> m_playerConfig.FB >> m_playerConfig.OR >> m_playerConfig.OG>> m_playerConfig.OB>> m_playerConfig.OT >> m_playerConfig.V >> m_playerConfig.S;
        fin >> temp  >> m_enemyConfig.SR >> m_enemyConfig.CR >> m_enemyConfig.OR >> m_enemyConfig.OG >> m_enemyConfig.OB >> m_enemyConfig.OT >> m_enemyConfig.VMIN >> m_enemyConfig.VMAX >> m_enemyConfig.L >> m_enemyConfig.SI;
        fin >> temp  >> m_bulletConfig.SR >> m_bulletConfig.CR>>m_bulletConfig.FR>>m_bulletConfig.FG>> m_bulletConfig.FB >> m_bulletConfig.OR >> m_bulletConfig.OG>> m_bulletConfig.OB>> m_bulletConfig.OT >> m_bulletConfig.V >> m_bulletConfig.Speed >> m_bulletConfig.L;      
    }
    m_window.create(VideoMode({1280,720}),"The Game");
    m_window.setFramerateLimit(60);
    if (!m_font.openFromFile("/home/cleanuser/Documents/GAME/other/codes/arial.ttf")) {
        cout<<"error in file opening";
        exit(-1);
    }
    m_text.setFont(m_font);
    m_text.setString("Score: " + to_string(m_score));
    m_text.setCharacterSize(30);
    spawnPlayer();
}

void Game::run()
{
    while(m_window.isOpen())
    {
        //pause functionality to be added
        // some will function and some will not while pause
        std::cout << "Before update: " << m_entities.getEntities("enemy").size() << " enemies\n";
        if(m_running){
            m_entities.update();
            
            std::cout << "After update: " << m_entities.getEntities("enemy").size() << " enemies\n";
            sUserInput();
            sMovement();
            sEnemySpawner();
            sLifespan();
            sCollision();
            sRender();
            m_currentFrame++;
        }
        else {
            sRender();
            sUserInput();
        }
    }
}

void Game::setPaused(bool paused) {
    m_running = paused; // If paused is true, m_running should be false and vice versa

    if (paused) {
        // Optionally stop game updates but keep rendering (if needed)
        std::cout << "Game is now paused.\n";
    } else {
        std::cout << "Game is resumed.\n";
    }

    sRender(); // Call render function to refresh the screen
}


void Game:: spawnPlayer()
{
    //all properties of player with corred values from config
    
    
    //create entity by calling EntityManager.addEntity(tag)
    // will return shared_ptr<Entity> so use auto to save typing
    auto entity = m_entities.addEntity("Player");
    if (entity) {
        entity->cTransform = make_shared<CTransform>(Vec2(200.0f, 200.0f), Vec2(0.0f, 0.0f), 0.0f);
        entity->cShape = make_shared<CShape>(m_playerConfig.SR, m_playerConfig.V, sf::Color(m_playerConfig.FR, m_playerConfig.FG, m_playerConfig.FB), sf::Color(m_playerConfig.OR, m_playerConfig.OG, m_playerConfig.OB), m_playerConfig.OT);
        entity->cInput = make_shared<CInput>();
        entity->cCollision = make_shared<CCollision>(m_playerConfig.CR);
        m_player = entity;
    } else {
        std::cerr << "Failed to create player entity!" << std::endl;
    }


    //since this will be our player , seting games player variable to this entity
    //this goes against entitymanager paradigm a little bit but we use player so much its worth it


    if (!m_player) {
        std::cout << "Player entity was not created!" << std::endl;
    }
    
}

void Game:: spawnEnemy()
{
    if(m_currentFrame-m_lastEnemySpawnTime<60)
    {
        return;
    }
    m_lastEnemySpawnTime=m_currentFrame;

    auto enemy=m_entities.addEntity("enemy");
    srand(time(0));
    float x = rand() % (m_window.getSize().x - 2 * m_enemyConfig.SR) + m_enemyConfig.SR;
    float y = rand() % (m_window.getSize().y - 2 * m_enemyConfig.SR) + m_enemyConfig.SR;

    // Ensure the enemy is not spawned on or near the player
    while (sqrt(pow(x - m_player->cTransform->pos.x, 2) + pow(y - m_player->cTransform->pos.y, 2)) < (m_enemyConfig.SR + m_player->cCollision->radius)) {
        x = rand() % (m_window.getSize().x - 2 * m_enemyConfig.SR) + m_enemyConfig.SR;
        y = rand() % (m_window.getSize().y - 2 * m_enemyConfig.SR) + m_enemyConfig.SR;
    }


    float vx = (rand()%(m_enemyConfig.VMAX - m_enemyConfig.VMIN+1)) + m_enemyConfig.VMIN;
    float vy = (rand()%(m_enemyConfig.VMAX - m_enemyConfig.VMIN+1)) + m_enemyConfig.VMIN;

    enemy->cTransform = make_shared<CTransform>(Vec2(x,y),Vec2(vx,vy),0.0f);
    enemy->cShape = make_shared<CShape>(m_enemyConfig.SR,rand()%m_playerConfig.V+3,Color(rand()%256,rand()%256,rand()%256),Color(rand()%256,rand()%256,rand()%256),m_enemyConfig.OT);
    enemy->cCollision = make_shared<CCollision>(m_enemyConfig.CR);
}

void Game::spawnSmallEnemies(shared_ptr<Entity> e)
{
    // Get the number of vertices (points) from the original enemy's shape.
    int numVertices = e->cShape->circle.getPointCount();
    
    // Extract original enemy properties.
    Vec2 originalPos = e->cTransform->pos;
    float originalRadius = e->cShape->circle.getRadius();
    int originalPoints = e->cShape->circle.getPointCount();
    sf::Color fillColor = e->cShape->circle.getFillColor();
    sf::Color outlineColor = e->cShape->circle.getOutlineColor();
    float outlineThickness = e->cShape->circle.getOutlineThickness();

    // Spawn a number of small enemies equal to the vertex count.
    for (int i = 0; i < numVertices; i++)
    {
         // Create a new small enemy entity.
         auto smallEnemy = m_entities.addEntity("smallenemy");
         if (!smallEnemy) {
             std::cerr << "Failed to create small enemy entity!" << std::endl;
             continue;
         }
         
         // Compute an angle to evenly disperse the small enemies in a circle.
         float angleDegrees = (360.0f / numVertices) * i;
         float angleRadians = angleDegrees * (3.14159265f / 180.0f);
         
         // Set a velocity vector; here we give them a small speed outward.
         float speed = 2.0f;
         Vec2 velocity(std::cos(angleRadians) * speed, std::sin(angleRadians) * speed);
         
         // Initialize the transform with the original enemy's position and the computed velocity.
         smallEnemy->cTransform = std::make_shared<CTransform>(originalPos, velocity, 0.0f);
         
         // Create a shape with half the radius. To mark them as worth double points,
         // we double the point count (which is later used in the score calculation).
         smallEnemy->cShape = std::make_shared<CShape>(originalRadius / 2.0f, originalPoints, fillColor, outlineColor, outlineThickness);
         
         // Adjust collision size proportionally.
         smallEnemy->cCollision = std::make_shared<CCollision>(e->cCollision->radius / 2.0f);
         
         // (Optional) Add additional components such as a lifespan if desired.
         smallEnemy->cLifespan = make_shared<CLifespan>(m_enemyConfig.L);
    }
}

void Game::spawnBullet(shared_ptr<Entity> entity, const Vec2 & target)
{
    // spawning of bullet that travels toward target
    // bullet speed as scalar speed
    //veclocity formuls given in notes
    Vec2 source = entity->cTransform->pos;

    // Compute direction vector
    Vec2 direction = target - source;
    // Normalize direction (to get unit vector)
    float length = sqrt(direction.x * direction.x + direction.y * direction.y);

    if (length > 0) direction /= length; // Avoid division by zero
    
        float speed=5.0;
    Vec2 velocity=direction*m_bulletConfig.Speed;
    
    auto bullet = m_entities.addEntity("bullet");
    if (!bullet) {
        std::cerr << "Error: Bullet entity creation failed!" << std::endl;
        return;
    }
    if (!bullet) {
        std::cerr << "Bullet creation failed!" << std::endl;
        return;
    }

    bullet->cTransform=make_shared<CTransform>(source,velocity,0);
    bullet->cShape= make_shared<CShape> (m_bulletConfig.SR, m_bulletConfig.CR, Color(m_bulletConfig.FR,m_bulletConfig.FG,m_bulletConfig.FB) , Color(m_bulletConfig.OR,m_bulletConfig.OG,m_bulletConfig.OB) , m_bulletConfig.OT); 
    bullet->cCollision = make_shared<CCollision>(m_bulletConfig.CR);
    bullet->cLifespan =make_shared<CLifespan> (m_bulletConfig.L);
}

void Game::spawnSpecialWeapon(shared_ptr<Entity> entity)
{
    // Get the number of points in the player's shape
    int numPoints = entity->cShape->circle.getPointCount();
    float angleStep = 360.0f / numPoints; // Angle difference between bullets
    // Example duration in seconds
    
    for (int i = 0; i < numPoints; i++)
    {
        float angle = i * angleStep;
        float radians = angle * (M_PI / 180.0f);
        
        // Calculate direction vector
        Vec2 direction(cos(radians), sin(radians));
        
        // Create bullet entity
        auto bullet = m_entities.addEntity("specialbullet");
        bullet->cTransform = make_shared<CTransform>(entity->cTransform->pos, direction*m_bulletConfig.Speed, 0);
        bullet->cShape = make_shared<CShape>(m_bulletConfig.SR, m_bulletConfig.V, Color(255,0,0), Color(0,0,0), m_bulletConfig.OT);
        bullet->cLifespan = make_shared<CLifespan>(2*m_bulletConfig.L); // Unlimited life
        bullet->cCollision=make_shared<CCollision>(m_bulletConfig.CR);
    }
    
    // Timer logic to disable special weapon
     // Disable special weapon after time runs out
}



void Game::sMovement()
{
    //implement all entity movement here
    // read m_player -> cInput component to determine if the player is moving
    for(auto& enemy: m_entities.getEntities("enemy"))
    {
        enemy->cTransform->pos += enemy -> cTransform -> velocity;
        enemy->cTransform->angle += 0.05;
        enemy->cShape->circle.setRotation(Angle(radians(enemy->cTransform->angle)));
    }

    for(auto& smallEnemy: m_entities.getEntities("smallenemy"))
    {
        smallEnemy->cTransform->pos += smallEnemy->cTransform->velocity;
        smallEnemy->cTransform->angle += 0.05;
        smallEnemy->cShape->circle.setRotation(Angle(radians(smallEnemy->cTransform->angle)));
    }

    if (!m_player || !m_player->cTransform) {
        std::cerr << "Error: m_player or m_player->cTransform is null!" << std::endl;
        return;
    }
    m_player->cTransform->angle+=1;
    m_player->cShape->circle.setRotation(Angle(radians(m_player->cTransform->angle)));

    if(m_player->cInput->up)
    {
        m_player->cTransform->velocity.y=-5;
    }
    if(m_player->cInput->down)
    {
        m_player->cTransform->velocity.y=5;
    }
    if(m_player->cInput->left)
    {
        m_player->cTransform->velocity.x=-5;
    }
    if(m_player->cInput->right)
    {
        m_player->cTransform->velocity.x =5;
    }
    if(!m_player->cInput->up && !m_player->cInput->down && !m_player->cInput->left && !m_player->cInput->right)
    {
        m_player->cTransform->velocity.x=0;
        m_player->cTransform->velocity.y=0;
    }

    m_player->cTransform->pos.x+=m_player->cTransform->velocity.x;
    m_player->cTransform->pos.y+=m_player->cTransform->velocity.y;

    float leftBound = m_player->cCollision->radius;
    float rightBound = m_window.getSize().x - m_player->cCollision->radius;
    float topBound = m_player->cCollision->radius;
    float bottomBound = m_window.getSize().y - m_player->cCollision->radius;

    // Clamp position within bounds
    if (m_player->cTransform->pos.x <= leftBound) {
        m_player->cTransform->pos.x = leftBound;
        m_player->cTransform->velocity.x = 0;  // Stop further movement in this direction
    }
    if (m_player->cTransform->pos.x >= rightBound) {
        m_player->cTransform->pos.x = rightBound;
        m_player->cTransform->velocity.x = 0;
    }
    if (m_player->cTransform->pos.y <= topBound) {
        m_player->cTransform->pos.y = topBound;
        m_player->cTransform->velocity.y = 0;
    }
    if (m_player->cTransform->pos.y >= bottomBound) {
        m_player->cTransform->pos.y = bottomBound;
        m_player->cTransform->velocity.y = 0;
    }
    
    auto sbullets = m_entities.getEntities("specialbullet");
    for (auto& sbullet : sbullets) {
        if (!sbullet || !sbullet->isAlive()) continue;
        if (!sbullet->cTransform) {
            std::cerr << "Error: Special Bullet missing cTransform!" << std::endl;
            continue;
        }

        std::cout << "Special Bullet Pos Before: " << sbullet->cTransform->pos.x 
                << ", " << sbullet->cTransform->pos.y 
                << " | Velocity: " << sbullet->cTransform->velocity.x 
                << ", " << sbullet->cTransform->velocity.y << std::endl;

        sbullet->cTransform->pos += sbullet->cTransform->velocity;

        std::cout << "Special Bullet Pos After: " << sbullet->cTransform->pos.x 
                << ", " << sbullet->cTransform->pos.y << std::endl;
    }
    
    auto bullets = m_entities.getEntities("bullet");

    if (bullets.empty()) {
        std::cerr << "No bullets available!" << std::endl;
        return;
    }

    
    std::cout << "Bullets count: " << bullets.size() << std::endl;
    for (auto& bullet : bullets) {
        if (!bullet->isAlive()) {
            std::cout << "Error: Bullet entity is null!" << std::endl;
            continue;
        }
    
        if (!bullet->cTransform) {  
            std::cout << "Error: Bullet missing cTransform!" << std::endl;
            continue;
        } 
    
        bullet->cTransform->pos += bullet->cTransform->velocity;
    }

}

void Game::sLifespan()
{
    // Iterate over all entities in the EntityManager
    for (auto& entity : m_entities.getEntities()) {
        // Skip entities that do not have a lifespan component.
        if (!entity->cLifespan)
            continue;
        
        // If the entity still has some lifespan left, decrement it.
        if (entity->cLifespan->remaining > 0) {
            entity->cLifespan->remaining--;

            // Calculate the fraction of life remaining.
            float fraction = static_cast<float>(entity->cLifespan->remaining) / entity->cLifespan->total;
            fraction = std::max(0.f, std::min(1.f, fraction)); // Clamp between 0 and 1

            // If the entity has a shape, update its transparency (alpha channel)
            if (entity->cShape) {
                // Update fill color's alpha
                sf::Color fillColor = entity->cShape->circle.getFillColor();
                fillColor.a = static_cast<unsigned char>(255 * fraction);
                entity->cShape->circle.setFillColor(fillColor);

                // Update outline color's alpha
                sf::Color outlineColor = entity->cShape->circle.getOutlineColor();
                outlineColor.a = static_cast<unsigned char>(255 * fraction);
                entity->cShape->circle.setOutlineColor(outlineColor);
            }
        } 
        else {
            // Lifespan expired; destroy the entity.
            entity->destroy();
        }
    }
}


void Game::sCollision()
{
    //implement all collision between entities;
    // use collision radius not shape radius

    for(auto& enemy : m_entities.getEntities("enemy"))
    {
        if( m_window.getSize().x  <= enemy->cTransform->pos.x + enemy->cCollision->radius)
        {
            enemy->cTransform->velocity.x*=(-1);
        }

        if( m_window.getSize().y <= enemy->cTransform->pos.y + enemy->cCollision->radius)
        {
            enemy->cTransform->velocity.y*=(-1);
        }

        if( enemy->cCollision->radius >= enemy->cTransform->pos.x)
        {
            enemy->cTransform->velocity.x*=(-1);
        }

        if(  enemy->cCollision->radius >= enemy->cTransform->pos.y)
        {
            enemy->cTransform->velocity.y*=(-1);
        }
    }

    for(auto& sbullet : m_entities.getEntities("specialbullet"))
    {
        if( m_window.getSize().x  <= sbullet->cTransform->pos.x + sbullet->cCollision->radius)
        {
            sbullet->cTransform->velocity.x*=(-1);
        }

        if( m_window.getSize().y <= sbullet->cTransform->pos.y + sbullet->cCollision->radius)
        {
            sbullet->cTransform->velocity.y*=(-1);
        }

        if( sbullet->cCollision->radius >= sbullet->cTransform->pos.x)
        {
            sbullet->cTransform->velocity.x*=(-1);
        }

        if(  sbullet->cCollision->radius >= sbullet->cTransform->pos.y)
        {
            sbullet->cTransform->velocity.y*=(-1);
        }
    }

    vector<shared_ptr<Entity>> bulletsToDestroy;
    vector<shared_ptr<Entity>> enemiesToDestroy;

    for (auto& b : m_entities.getEntities("bullet")) 
    {
        if (!b->cTransform || !b->cCollision)
            continue;  // Prevent null access

        Vec2 bulletCenter = b->cTransform->pos + Vec2(b->cCollision->radius, b->cCollision->radius);

        // Process both normal enemies and small enemies if needed.
        vector<shared_ptr<Entity>> allEnemies;
        auto normalEnemies = m_entities.getEntities("enemy");
        auto smallEnemies = m_entities.getEntities("smallenemy");
        allEnemies.insert(allEnemies.end(), normalEnemies.begin(), normalEnemies.end());
        allEnemies.insert(allEnemies.end(), smallEnemies.begin(), smallEnemies.end());

        for (auto& e : allEnemies) 
        {
            if (!e->cTransform || !e->cCollision)
                continue;  // Prevent null access

            // Skip if this enemy has already been processed for a collision.
            if (e->killed)
                continue;

            Vec2 enemyCenter = e->cTransform->pos + Vec2(e->cCollision->radius, e->cCollision->radius);

            float dx = bulletCenter.x - enemyCenter.x;
            float dy = bulletCenter.y - enemyCenter.y;
            float distance = sqrt(dx * dx + dy * dy);

            if (distance <= (b->cCollision->radius + e->cCollision->radius)) 
            {
                // Mark the enemy as killed so it is processed only once.
                e->killed = true;

                // Only spawn small enemies if this enemy is a normal enemy.
                if(e->tag() == "enemy") {
                    spawnSmallEnemies(e);
                }
                
                // Update the score based on the enemy's point count.
                if(e->tag()=="enemy")
                {
                    m_score += 100 * (e->cShape->circle.getPointCount());
                }
                else if(e->tag()=="smallenemy")
                {
                    m_score += 2 * 10 * (e->cShape->circle.getPointCount());
                }

                bulletsToDestroy.push_back(b);
                enemiesToDestroy.push_back(e);
            }
        }
    }

    for (auto& b : m_entities.getEntities("specialbullet")) 
    {
        if (!b->cTransform || !b->cCollision)
            continue;  // Prevent null access

        Vec2 bulletCenter = b->cTransform->pos + Vec2(b->cCollision->radius, b->cCollision->radius);

        // Process both normal enemies and small enemies if needed.
        vector<shared_ptr<Entity>> allEnemies;
        auto normalEnemies = m_entities.getEntities("enemy");
        auto smallEnemies = m_entities.getEntities("smallenemy");
        allEnemies.insert(allEnemies.end(), normalEnemies.begin(), normalEnemies.end());
        allEnemies.insert(allEnemies.end(), smallEnemies.begin(), smallEnemies.end());

        for (auto& e : allEnemies) 
        {
            if (!e->cTransform || !e->cCollision)
                continue;  // Prevent null access

            // Skip if this enemy has already been processed for a collision.
            if (e->killed)
                continue;

            Vec2 enemyCenter = e->cTransform->pos + Vec2(e->cCollision->radius, e->cCollision->radius);

            float dx = bulletCenter.x - enemyCenter.x;
            float dy = bulletCenter.y - enemyCenter.y;
            float distance = sqrt(dx * dx + dy * dy);

            if (distance <= (b->cCollision->radius + e->cCollision->radius)) 
            {
                // Mark the enemy as killed so it is processed only once.
                e->killed = true;

                // Only spawn small enemies if this enemy is a normal enemy.
                if(e->tag() == "enemy") {
                    spawnSmallEnemies(e);
                }
                
                // Update the score based on the enemy's point count.
                if(e->tag()=="enemy")
                {
                    m_score += 100 * (e->cShape->circle.getPointCount());
                }
                else if(e->tag()=="smallenemy")
                {
                    m_score += 2 * 10 * (e->cShape->circle.getPointCount());
                }

                bulletsToDestroy.push_back(b);
                enemiesToDestroy.push_back(e);
            }
        }
    }

    // Also check collisions between player and enemies as before...
    auto playervector = m_entities.getEntities("Player");
    if (!playervector.empty()) {
        auto player = playervector[0];
        Vec2 playercenter = player->cTransform->pos + Vec2(player->cCollision->radius, player->cCollision->radius);
        for (auto& e : m_entities.getEntities("enemy")) {
            if (!e->cTransform || !e->cCollision)
                continue;
            Vec2 enemyCenter = e->cTransform->pos + Vec2(e->cCollision->radius, e->cCollision->radius);
            float dx = playercenter.x - enemyCenter.x;
            float dy = playercenter.y - enemyCenter.y;
            float distance = sqrt(dx * dx + dy * dy);
            if (distance <= (player->cCollision->radius + e->cCollision->radius)) {
                showGameOverWindow();
            }
        }
    }

    // Destroy marked entities after iteration.
    for (auto& b : bulletsToDestroy)
        b->destroy();
    for (auto& e : enemiesToDestroy)
        e->destroy();

}

void Game::sRender() {
    // Clear the window before rendering anything
    m_window.clear();

    // Draw the player (if it exists)
    if (m_player) {
        // Create a Vector2f for the position
        sf::Vector2f position(m_player->cTransform->pos.x, m_player->cTransform->pos.y);
        m_player->cShape->circle.setPosition(position);
        m_window.draw(m_player->cShape->circle);
    }

    // Draw other entities (bullets) in the game
    for (const auto& entity : m_entities.getEntities()) {
        if (!entity->isAlive()) continue; 
        if (entity->cShape) {
            // Create a Vector2f for the position of each entity
            sf::Vector2f position(entity->cTransform->pos.x, entity->cTransform->pos.y);
            entity->cShape->circle.setPosition(position);

            // Draw the shape of the entity (bullet, etc.)
            m_window.draw(entity->cShape->circle);
        }
    }
    // Draw the score text on the screen
    m_text.setString("Score : "+ to_string(m_score));
    m_window.draw(m_text);

    // Display the updated window
    m_window.display();
}




void Game :: sEnemySpawner()
{
    // spawning enemy code
    //use m_currentFrame-m_lastEnemySpawnTime to determine the time to spawn the enemy
    int timesincelastspawn = m_currentFrame-m_lastEnemySpawnTime;
    // int spawninterwal= max(m_enemyConfig.SI-(m_currentFrame/500),20);
    int spawninterwal=m_enemyConfig.SI;
    if(timesincelastspawn>= spawninterwal )
    {
        if(m_entities.getEntities("enemy").size()<10)
        {
            spawnEnemy();
        }
    }
}

void Game:: sUserInput()
{
    //handle input
    //only set players input componenet variables here
    //DONT PUT MOVEMENT LOGIC HERE

    while(std::optional<sf::Event> event = m_window.pollEvent())
    {
        if(event->is<sf::Event::Closed>())
        {
            std::cout << "Restarting game...\n";
            m_entities.clear();
            m_running = false;
            m_window.close();
            return;
        }

        if(event->is<Event::KeyPressed>())
        {
            auto keyevent=event->getIf<Event::KeyPressed>();
            switch (keyevent->code)
            {
            case sf:: Keyboard::Key::W:
                m_player->cInput->up=true;
                break;
            case sf:: Keyboard::Key::A:
                m_player->cInput->left=true;
                break;
            case sf:: Keyboard::Key::S:
                m_player->cInput->down=true;
                break;
            case sf:: Keyboard::Key::D:
                m_player->cInput->right=true;
                break;
            case sf:: Keyboard::Key::Space:
                setPaused(!m_running);
                break;
            case sf::Keyboard::Key::Q:
            {
                int fps=60;
                int interval=2*fps;
                int timeSinceLastSpecialSpawn = m_currentFrame - m_lastSpecialWeaponSpawnTime;
                 // Reduce interval over time but keep a minimum
                
                if (timeSinceLastSpecialSpawn >= interval) 
                {
                        spawnSpecialWeapon(m_player);
                        m_lastSpecialWeaponSpawnTime = m_currentFrame; // Update last spawn time
                }            
                break;
            }
            default:
                break;
            }
        }

        if(event->is<Event::KeyReleased>())
        {
            auto keyevent=event->getIf<Event::KeyReleased>();

            switch(keyevent->code)
            {
                case sf:: Keyboard::Key::W:
                m_player->cInput->up=false;
                break;
            case sf:: Keyboard::Key::A:
                m_player->cInput->left=false;
                break;
            case sf:: Keyboard::Key::S:
                m_player->cInput->down=false;
                break;
            case sf:: Keyboard::Key::D:
                m_player->cInput->right=false;
                break;
            default:
                break;
            }
        }

        if (event->is<sf::Event::MouseButtonPressed>())
        {
            if (auto mouseEvent = event->getIf<sf::Event::MouseButtonPressed>())
            {
                std::cout << "Mouse button pressed: " << static_cast<int>(mouseEvent->button) << std::endl;

                if (mouseEvent->button == sf::Mouse::Button::Left)  // ✅ Correct SFML 3.0.0 way
                {
                    sf::Vector2i mousepos = sf::Mouse::getPosition(m_window);
                    std::cout << "Mouse Position: " << mousepos.x << " " << mousepos.y << std::endl;
                    spawnBullet(m_player, mousepos);
                }
            }
        }
    }
}

void Game::showGameOverWindow()
{
    cout << "Game Over!" << endl;
    m_running = false;

    sf::RenderWindow gameOverWindow(sf::VideoMode({400, 200}), "Game Over");
    sf::Font font;
    if (!font.openFromFile("/home/shivrajsinh-vala/Downloads/arial-font/arial.ttf")) {
        cout << "Font Error!" << endl;
        return;
    }

    sf::Text message=Text(font,"Game Over! Click to Restart",30);
    message.setFont(m_font);
    message.setString("Score : " + to_string(m_score));
    message.setCharacterSize(30);
    message.setPosition({50, 80});
    message.setFillColor(sf::Color::White);

    while (gameOverWindow.isOpen()) {
        while(std::optional<sf::Event> event = gameOverWindow.pollEvent())
        {
            if(event->is<sf::Event::Closed>())
            {
                gameOverWindow.close();
                m_entities.clear();  // Clear all entities
                m_score = 0;
                m_currentFrame = 0;
                m_lastEnemySpawnTime = 0;

                spawnPlayer();  // Respawn player
                m_running = true;  
                run();  // Restart the game loop
            }

            // if (event->is<sf::Event::MouseButtonPressed>()) {
            //     gameOverWindow.close();

            //     // Reset game state
            //     m_entities.clear();  // Clear all entities
            //     m_score = 0;
            //     m_currentFrame = 0;
            //     m_lastEnemySpawnTime = 0;

            //     spawnPlayer();  // Respawn player
            //     m_running = true;  
            //     run();  // Restart the game loop
            // }
        }

        gameOverWindow.clear();
        gameOverWindow.draw(message);
        gameOverWindow.display();
    }
}

void Game::resetGame()
{
    Game::run();
}