#include "gamestate.h"
#include <thread>
#include <chrono>
#include <iostream>

GameState* GameState::m_unique_instance = nullptr;

GameState::GameState()
    : m_current_level(nullptr), m_player(nullptr), m_enemy(nullptr),
    m_first_level(nullptr), m_second_level(nullptr), m_third_level(nullptr) {
}

void GameState::init() {
    ChangeLevel();
}


void GameState::draw() {
    if (m_current_level) {
        m_current_level->draw(); 
    }
}

void GameState::ChangeLevel() {

    counter++;
    if (counter == 1) {

        m_player = new Player("Player");
        m_player->init();

        m_first_level = new Level("1.lvl");
        m_first_level->init();

        m_current_level = m_first_level;
    }
    if (counter == 2) {
        int lives_transport1_2 = getPlayer()->getLives();
        int money_transport1_2 = getPlayer()->getMoney();
        int meat_transport = getPlayer()->getMeat();
        std::vector<std::string> helper_sprites = getPlayer()->m_sprites;

        bool golem = getPlayer()->getGolem();
        bool man = getPlayer()->getMan();
        bool robot = getPlayer()->getRobot();

        m_player = new Player("Player");
        m_player->init();

        getPlayer()->m_sprites = helper_sprites;
        getPlayer()->m_lives = lives_transport1_2;
        getPlayer()->m_money = money_transport1_2;
        getPlayer()->meats = meat_transport;
     

        getPlayer()->setGolemF(golem);
        getPlayer()->setManF(man);
        getPlayer()->setRobotF(robot);

    
        m_second_level = new Second_level("2.lvl");
        m_second_level->init();

        m_current_level = m_second_level;
    }

    if (counter == 3) {

        int lives_transport1_2 = getPlayer()->getLives();
        int money_transport1_2 = getPlayer()->getMoney();
        int meat_transport = getPlayer()->getMeat();
        std::vector<std::string> helper_sprites = getPlayer()->m_sprites;

        bool golem = getPlayer()->getGolem();
        bool man = getPlayer()->getMan();
        bool robot = getPlayer()->getRobot();

        m_player = new Player("Player");
        m_player->init();

        getPlayer()->m_sprites = helper_sprites;
        getPlayer()->m_lives = lives_transport1_2;
        getPlayer()->m_money = money_transport1_2;
        getPlayer()->meats = meat_transport;


        getPlayer()->setGolemF(golem);
        getPlayer()->setManF(man);
        getPlayer()->setRobotF(robot);


        m_third_level = new Third_Level("3.lvl");
        m_third_level->init();

        m_current_level = m_third_level;
    }
}
void GameState::update(float dt) {
    if (dt > 500) {
        return; 
    }

    
    float sleep_time = std::max(0.0f, 17.0f - dt);
    std::this_thread::sleep_for(std::chrono::duration<float, std::milli>(sleep_time));

    if (m_current_level) {
        m_current_level->update(dt); 
    }

    if (m_player) {
        m_player->update(dt); 
    }

   
    m_debugging = graphics::getKeyState(graphics::SCANCODE_0);
}

GameState* GameState::getInstance() {
    if (m_unique_instance == nullptr) {
        m_unique_instance = new GameState();
    }
    return m_unique_instance;
}

GameState::~GameState() {
    if (m_first_level) {
        delete m_first_level;
        m_first_level = nullptr;
    }

    if (m_second_level) {
        delete m_second_level;
        m_second_level = nullptr;
    }

    if (m_third_level) {
        delete m_third_level;
        m_third_level = nullptr;
    }

    if (m_player) {
        delete m_player;
        m_player = nullptr;
    }

    if (m_enemy) {
        delete m_enemy;
        m_enemy = nullptr;
    }

}

std::string GameState::getAssetDir() {
    return m_asset_path;
}

std::string GameState::getFullAssetPath(const std::string& asset) {
    return m_asset_path + asset;
}













