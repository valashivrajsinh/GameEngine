#include<iostream>
#include"EntityManager.h"
using namespace sf;
using namespace std;
struct PlayerConfig { int SR, CR, FR, FG, FB, OR, OG, OB, OT, V; float S; };
struct EnemyConfig  { int SR, CR, OR, OG, OB, OT, VMIN, VMAX, L, SI; float SMIN; };
struct BulletConfig { int SR, CR, FR, FG, FB, OR, OG, OB, OT, V, L; float Speed; };

class Game
{
    RenderWindow    m_window;
    EntityManager   m_entities;
    Font            m_font;
    Text            m_text;
    PlayerConfig    m_playerConfig;
    EnemyConfig     m_enemyConfig;
    BulletConfig    m_bulletConfig;
    int             m_score = 0;
    int             m_currentFrame = 0;
    int             m_lastEnemySpawnTime = 0;
    bool            m_paused = false;
    bool            m_running = true ;
    int             m_lastSpecialWeaponSpawnTime=0;

    shared_ptr<Entity>  m_player;


    void init(const string & config);
    void setPaused(bool paused);
    void showGameOverWindow();  
    void resetGame();

    void sMovement();
    void sUserInput();
    void sLifespan();
    void sRender();
    void sEnemySpawner();
    void sCollision();

    void spawnPlayer();
    void spawnEnemy();
    void spawnSmallEnemies(shared_ptr<Entity> entity);
    void spawnBullet(shared_ptr<Entity> entity, const Vec2 & mousePos);
    void spawnSpecialWeapon(shared_ptr<Entity> entity);

    public:

    Game(const string & config);

    void run();

};
