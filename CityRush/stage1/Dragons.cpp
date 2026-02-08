#include "Enemy.h"
#include "gamestate.h"
#include <sgg/graphics.h>
#include <iostream>
#include "util.h"


void Dragons::ChangeSpritesReverse() {
    if (m_isMovingRight) {
        m_sprites_drake.clear();
        m_sprites_drake.push_back(m_state->getFullAssetPath("dragon1.png"));
        m_sprites_drake.push_back(m_state->getFullAssetPath("dragon2.png"));
        m_sprites_drake.push_back(m_state->getFullAssetPath("dragon3.png"));

    }                                                                                         
    else {
        m_sprites_drake.clear();
        m_sprites_drake.push_back(m_state->getFullAssetPath("Adragon1.png"));
        m_sprites_drake.push_back(m_state->getFullAssetPath("Adragon2.png"));
        m_sprites_drake.push_back(m_state->getFullAssetPath("Adragon3.png"));


    }
}


void Dragons::draw() {
    if (m_state->m_debugging) {
        graphics::drawRect(m_pos_x, m_pos_y, 1.2, 0.8, m_brush_drake_debug);
    }
    int s = (int)fmodf(1000 - m_pos_x * 5.0f, m_sprites_drake.size());                 
    m_brush_drake.texture = m_sprites_drake[s];
    graphics::drawRect(m_pos_x, m_pos_y, m_width*1.5, m_height*1.5, m_brush_drake);
}

void Dragons::moveEnemy(float dt) {
    if (m_isMovingRight) {
        m_pos_x += drake_speed * (dt / 1000.0f);
    }
    else {
        m_pos_x -= drake_speed * (dt / 1000.0f);
    }
}


void Dragons::init() {
    m_sprites_drake.clear();

    m_brush_drake.texture = m_state->getFullAssetPath(drake_texture);
    m_brush_drake.fill_opacity = 1.0f;
    m_brush_drake.outline_opacity = 0.0f;


    m_sprites_drake.push_back(m_state->getFullAssetPath("dragon1.png"));
    m_sprites_drake.push_back(m_state->getFullAssetPath("dragon2.png"));
    m_sprites_drake.push_back(m_state->getFullAssetPath("dragon3.png"));


    ;
    m_brush_drake_debug.fill_opacity = 0.1f;



    SETCOLOR(m_brush_drake_debug.fill_color, 0.0f, 0.0f, 1.0f);
    SETCOLOR(m_brush_drake_debug.outline_color, 0.2f, 0.2f, 1.0f);



}

void Dragons::reset() {
    Dragons::init();                                                                           
}