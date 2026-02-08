#include "Enemy.h"
#include "gamestate.h"
#include <sgg/graphics.h>
#include <iostream>
#include "util.h"


void Enemy::ChangeSpritesReverse() {
    if (m_isMovingRight) {
        m_sprites_enemy.clear();
        m_sprites_enemy.push_back(m_state->getFullAssetPath("ninja_walking1.png"));
        m_sprites_enemy.push_back(m_state->getFullAssetPath("ninja_walking2.png"));
        m_sprites_enemy.push_back(m_state->getFullAssetPath("ninja_walking3.png"));
        m_sprites_enemy.push_back(m_state->getFullAssetPath("ninja_walking4.png"));
        m_sprites_enemy.push_back(m_state->getFullAssetPath("ninja_walking5.png"));

    }                                                                                          
    else {
        m_sprites_enemy.clear();
        m_sprites_enemy.push_back(m_state->getFullAssetPath("Aninja_walking1.png"));
        m_sprites_enemy.push_back(m_state->getFullAssetPath("Aninja_walking2.png"));
        m_sprites_enemy.push_back(m_state->getFullAssetPath("Aninja_walking3.png"));
        m_sprites_enemy.push_back(m_state->getFullAssetPath("Aninja_walking4.png"));
        m_sprites_enemy.push_back(m_state->getFullAssetPath("Aninja_walking5.png"));


    }
}

void Enemy::draw() {
    if (m_state->m_debugging) {
        graphics::drawRect(m_pos_x, m_pos_y, 0.6, 0.8, m_brush_enemy_debug);
    }
    int s = (int)fmodf(1000 - m_pos_x * 10.0f, m_sprites_enemy.size());             
    m_brush_enemy.texture = m_sprites_enemy[s];
    graphics::drawRect(m_pos_x, m_pos_y, m_width, m_height, m_brush_enemy);
}

void Enemy::moveEnemy(float dt) {
    if (m_isMovingRight) {
        m_pos_x += m_speed * (dt / 1000.0f);
    }
    else {
        m_pos_x -= m_speed * (dt / 1000.0f);
    }
}


void Enemy::init() {
    m_sprites_enemy.clear();

    m_brush_enemy.texture = m_state->getFullAssetPath(m_texture);
    m_brush_enemy.fill_opacity = 1.0f;
    m_brush_enemy.outline_opacity = 0.0f;


    m_sprites_enemy.push_back(m_state->getFullAssetPath("ninja_walking1.png"));
    m_sprites_enemy.push_back(m_state->getFullAssetPath("ninja_walking2.png"));
    m_sprites_enemy.push_back(m_state->getFullAssetPath("ninja_walking3.png"));
    m_sprites_enemy.push_back(m_state->getFullAssetPath("ninja_walking4.png"));                
    m_sprites_enemy.push_back(m_state->getFullAssetPath("ninja_walking5.png"));

    m_brush_enemy_debug.fill_opacity = 0.1f;
    SETCOLOR(m_brush_enemy_debug.fill_color, 0.0f, 0.0f, 1.0f);
    SETCOLOR(m_brush_enemy_debug.outline_color, 0.2f, 0.2f, 1.0f);



}

void Enemy::reset() {
    Enemy::init();                                                                         
}
