#pragma once
#include "gameobject.h"
#include "box.h"
#include <sgg/graphics.h>
#include <vector>
#include <string>
#include <iostream>


#define BASE_ENEMY_H


class Base_Enemy : public virtual GameObject, public virtual Box {
public:
    bool m_isMovingRight = true;

    Base_Enemy(float pos_x, float pos_y, float width, float height, const std::string& texture)
        : GameObject("BaseEnemy"), Box(pos_x, pos_y, width, height) {
    }

    virtual void reset() {};
    virtual void update(float dt) override;
    virtual void reverseDirection();
    virtual void setPosition(float pos_x, float pos_y);
    virtual void draw() override {};
    virtual void moveEnemy(float dt) {};
    virtual void init() override {};
    virtual void ChangeSpritesReverse() {};
};


#define ENEMY_H


class Enemy : public Base_Enemy {
public:
    float m_speed = 1.3f;

    graphics::Brush m_brush_enemy;
    graphics::Brush m_brush_enemy_debug;
    std::vector<std::string> m_sprites_enemy;
    std::string m_texture;

    Enemy(float pos_x, float pos_y, float width, float height, const std::string& texture)
        : Base_Enemy(pos_x, pos_y, width, height, texture),
        GameObject("Enemy"), Box(pos_x, pos_y, width, height), m_texture(texture) {
    }

    void init() override ;
    void reset() override ;
    void ChangeSpritesReverse() override ;
    void draw() override ;
    void moveEnemy(float dt) override ;
};

#define DRAGONS_H

class Dragons : public Base_Enemy {
public:
    float drake_speed = 1.6f;

    graphics::Brush m_brush_drake;
    graphics::Brush m_brush_drake_debug;
    std::vector<std::string> m_sprites_drake;
    std::string drake_texture;

    Dragons(float pos_x, float pos_y, float width, float height, const std::string& texture)
        : Base_Enemy(pos_x, pos_y, width, height, texture),
        GameObject("Dragon"), Box(pos_x, pos_y, width, height), drake_texture(texture) {
    }

    void draw() override ;
    void reset() override ;
    void init() override ;
    void moveEnemy(float dt) override ;
    void ChangeSpritesReverse() override;
};

