#include "Enemy.h"
#include "gamestate.h"
#include <sgg/graphics.h>
#include <iostream>
#include "util.h"

void Base_Enemy::setPosition(float m_pos_x, float m_pos_y) {
    this->m_pos_x = m_pos_x;
    this->m_pos_y = m_pos_y;                                                                        
}
void Base_Enemy::update(float dt) {
    moveEnemy(dt);

    if (m_pos_x < 0.1) {
        m_pos_x = 0.1;
        reverseDirection();
        ChangeSpritesReverse();
    }                                           

    if (m_pos_x > 9.9) {
        m_pos_x = 9.9;
        reverseDirection();
        ChangeSpritesReverse();
    }

}

void Base_Enemy::reverseDirection() {
    if (m_isMovingRight) {

        m_pos_x -= 0.1;
    }
    else {                               
        m_pos_x += 0.1;
    }

    m_isMovingRight = !m_isMovingRight;
    ChangeSpritesReverse();
}
