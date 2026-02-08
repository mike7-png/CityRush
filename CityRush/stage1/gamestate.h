#ifndef GAMESTATE_H
#define GAMESTATE_H

#include <string>
#include <sgg/graphics.h>
#include "level.h"
#include "Second_level.h"
#include "players.h"
#include "Enemy.h"

using namespace std;

class GameState {
private:
    string m_asset_path = "assets\\";

    float m_canvas_width = 10.0f;
    float m_canvas_height = 10.0f;
    

    static GameState* m_unique_instance;

    GameState();

    class Player* m_player = nullptr;
    class Base_Enemy* m_enemy = nullptr;

    
    class Base_Level* m_current_level = nullptr;
    class Base_Level* m_first_level = nullptr;
    class Base_Level* m_second_level = nullptr;
    class Base_Level* m_third_level = nullptr;

public:
    int counter = 0;
    float m_global_offset_x = 0.0f;
    float m_global_offset_y = 0.0f;
    bool m_debugging = false;

    void ChangeLevel();
    void init();
    void draw();
    void update(float dt);

    static GameState* getInstance();

    virtual ~GameState();

    float getCanvasWidth() const { return m_canvas_width; }
    float getCanvasHeight() const { return m_canvas_height; }

    string getAssetDir();
    string getFullAssetPath(const string& asset);

    Player* getPlayer() const { return m_player; }
    Base_Level* getLevel() const { return m_current_level; }
    Base_Enemy* getEnemy() const { return m_enemy; }
    
};

#endif

