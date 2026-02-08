#pragma once

#define LEVELBASE_H

#include <vector>
#include "players.h"
#include <list>
#include <sgg/graphics.h>
#include "gamestate.h"
#include "Enemy.h"


class Base_Level : public GameObject {
protected:
    graphics::Brush m_brush_background;
    const float m_block_size = 0.5f;
    const float m_center_x = 5.0f;
    const float m_center_y = 10.0f;

    graphics::Brush m_block_brush;
    graphics::Brush m_block_brush_debug;
    std::vector<Box> m_blocks;
    std::vector<string> m_block_names;


    graphics::Brush m_block_brush_invisible;
    graphics::Brush m_block_brush_invisible_debug;
    std::vector<Box> m_blocks_invisible;
    std::vector<string> m_block_names_invisible;


    graphics::Brush m_block_brush_money;
    graphics::Brush m_block_brush_money_debug;
    std::vector<Box> m_blocks_money;
    std::vector<string> m_blocks_names_money;




    graphics::Brush m_block_brush_hearts;
    graphics::Brush m_block_brush_hearts_debug;
    graphics::Brush m_block_brush_hearts0;
    graphics::Brush m_block_brush_hearts1;
    graphics::Brush m_block_brush_hearts2;
    graphics::Brush m_block_brush_hearts3;
    graphics::Brush m_block_brush_hearts4;
    graphics::Brush m_block_brush_wallet;



    graphics::Brush m_block_brush_winlife;
    graphics::Brush m_block_brush_winlife_debug;
    std::vector<Box> m_block_winlife;
    std::vector<string> m_block_names_winlife;


    
    
    
    std::vector<Box> m_blocks_hearts;
    std::vector<string> m_blocks_names_hearts;



   std::vector<string> m_blocks_names_portal;
   std::vector<Box> m_blocks_portal;
    graphics::Brush m_block_brush_portal;
   graphics::Brush m_block_brush_portal_debug;


    graphics::Brush brush_moneytext;
    graphics::Brush brush_moneytext_debug;



    std::vector<GameObject*> m_static_objects;
    std::list<GameObject*> m_dynamic_objects;

    virtual void drawBlock(int i);
    virtual void drawPortal(int i);
    virtual void drawBlockinvisible(int i);
    virtual void drawBlockMoney(int i);
    virtual void drawBlockHearts(int i);
    virtual void drawWallet();
    virtual void drawWinLife(int i);
    virtual void checkCollisions();

    virtual void updateIntro();
    virtual void updateLevel(float dt);
    virtual void updateHelp();
    virtual void updateMusic();
    virtual void updateChoose();
    virtual void updateExitWindow();
    virtual void updateWIN();

    virtual void drawIntro();
    virtual void drawWIN();
    virtual void drawLevel();
    virtual void drawHelp();
    virtual void drawMusic();
    virtual void drawChoose();
    virtual void drawExitWindow();

    std::vector<Enemy> enemies;
    std::vector<Dragons> drakes;

public:

    bool flagR;
    bool flagM;
    bool flagG;
    virtual void update(float dt) override;
    virtual void init() override;
    virtual void draw() override;
    Base_Level(const std::string& name = "Level0") {};
    virtual ~Base_Level();
    typedef enum { STARTING, PLAYING, HELPING, MUSIC, EXIT, CHOOSE, WIN } status_t;

    status_t state = STARTING;
};



#define LEVEL_H

#include "gameobject.h"
#include <sgg/graphics.h>
#include <string>
#include <vector>
#include "players.h"
#include <list>
#include "gamestate.h"
#include "Enemy.h"

class Level : public Base_Level {
public:
    Level(const std::string& name = "Level0") {};
    ~Level();
    void drawLevel()override;
    void init() override;  
};

#define SECOND_LEVEL_H

class Second_level : public Level {
public:
    status_t state = PLAYING;
    Second_level(const std::string& name = "Level1") {};
    ~Second_level();
    void drawLevel()override;
    void init() override;
};

#define THIRD_LEVEL_H

class Third_Level : public Second_level {
public:
    status_t state = PLAYING;
    Third_Level(const std::string& name = "Level2") {};
    ~Third_Level();
    void drawLevel()override;
    void init() override;
};
