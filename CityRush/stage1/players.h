#pragma once

#include "gameobject.h"
#include "box.h"
#include <sgg/graphics.h>
#include <vector>

class Player : public GameObject, public Box {;

public:

    graphics::Brush m_brush_player;
    graphics::Brush m_brush_player_debug;
    std::vector<std::string> m_sprites;

    const float m_accel_vertical = 6.0f;
    const float m_accel_horizontal = 40.0f;
    const float m_max_velocity = 10.0f;

    int m_money = 0;
    int hundtrets = 0;
    int m_lives = 3;
    int meats = 0;


    bool flagR;
    bool flagM;
    bool flagG;

    bool getGolem() const;
    bool getMan() const;
    bool getRobot() const;

    void setGolemF(bool flag);
    void setManF(bool flag);
    void setRobotF(bool flag);

    const float velocity = 2.0f;
    const float m_gravity = 10.0f;
    float m_vx = 0.0f;
    float m_vy = 0.0f;

    Player(string name) : GameObject(name) {}

    void update(float dt) override;
    void init() override;
    void draw() override;

    void movePlayer(float dt);
    

    void addMoney(int amount);
    void addMoneyForBlock(const std::string& blockName);
    int getMoney() const;
    int getHundtrets() const;


    void ReduceLifes();
    int getLives() const;


    void addMeat();
    int getMeat() const;

    float getPosX() const;
    float getPosY() const;
    void setPosX(float x);
    void setPosY(float y);


    void debugDraw();
};
