#include "players.h"
#include "gamestate.h"
#include <sgg/graphics.h>
#include <iostream>
#include "util.h"



void Player::init() {

    m_pos_x = 1.0f;
    m_pos_y = 8.2f;
    m_width /= 2.0f;
    int hundtrets = 0;

    m_brush_player.fill_opacity = 1.0f;
    m_brush_player.outline_opacity = 0.0f;

    m_brush_player.texture = m_state->getFullAssetPath("wraios1.png");
    
    int m_lives = 3;

    m_money = 0;
}


void Player::update(float dt) {
    movePlayer(dt);
    m_state->m_global_offset_x = m_state->getCanvasWidth() / 2.0f - m_pos_x;
    m_state->m_global_offset_y = m_state->getCanvasHeight() / 2.0f - m_pos_y;

    GameObject::update(dt);
}

void Player::movePlayer(float dt) {
    float delta_time = dt / 1000.0f;

    if (graphics::getKeyState(graphics::SCANCODE_A)) {
        m_pos_x -= delta_time * velocity;
        if (getMan()) {
            m_sprites.clear();
            m_sprites.push_back(m_state->getFullAssetPath("Awraios8.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Awraios7.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Awraios6.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Awraios5.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Awraios4.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Awraios3.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Awraios2.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Awraios1.png"));
            
        }
        if (getGolem()) {
            m_sprites.clear();
            m_sprites.push_back(m_state->getFullAssetPath("Agolem10.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Agolem9.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Agolem8.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Agolem7.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Agolem6.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Agolem5.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Agolem4.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Agolem3.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Agolem2.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Agolem1.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Agolem.png"));
        }
        if (getRobot()) {
            m_sprites.clear();
            m_sprites.push_back(m_state->getFullAssetPath("Boing-left0.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-left1.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-left2.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-left3.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-left4.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-left5.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-left6.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-left7.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-left8.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-left9.png"));
        }
    }
    if (graphics::getKeyState(graphics::SCANCODE_D)) {
        m_pos_x += delta_time * velocity;
        if (getMan()) {
            m_sprites.clear();
            m_sprites.push_back(m_state->getFullAssetPath("wraios1.png"));
            m_sprites.push_back(m_state->getFullAssetPath("wraios2.png"));
            m_sprites.push_back(m_state->getFullAssetPath("wraios3.png"));
            m_sprites.push_back(m_state->getFullAssetPath("wraios4.png"));
            m_sprites.push_back(m_state->getFullAssetPath("wraios5.png"));
            m_sprites.push_back(m_state->getFullAssetPath("wraios6.png"));
            m_sprites.push_back(m_state->getFullAssetPath("wraios7.png"));
            m_sprites.push_back(m_state->getFullAssetPath("wraios8.png"));

        }
        if (getGolem()) {
            m_sprites.clear();
            m_sprites.push_back(m_state->getFullAssetPath("golem.png"));
            m_sprites.push_back(m_state->getFullAssetPath("golem2.png"));
            m_sprites.push_back(m_state->getFullAssetPath("golem3.png"));
            m_sprites.push_back(m_state->getFullAssetPath("golem4.png"));
            m_sprites.push_back(m_state->getFullAssetPath("golem5.png"));
            m_sprites.push_back(m_state->getFullAssetPath("golem6.png"));
            m_sprites.push_back(m_state->getFullAssetPath("golem7.png"));
            m_sprites.push_back(m_state->getFullAssetPath("golem8.png"));
            m_sprites.push_back(m_state->getFullAssetPath("golem9.png"));
            m_sprites.push_back(m_state->getFullAssetPath("golem10.png"));
        }
        if (getRobot()) {
            m_sprites.clear();
            m_sprites.push_back(m_state->getFullAssetPath("Boing-right9.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-right8.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-right7.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-right6.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-right5.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-right4.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-right3.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-right2.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-right1.png"));
            m_sprites.push_back(m_state->getFullAssetPath("Boing-right0.png"));
        }
    }

    m_vx = std::min(m_max_velocity, m_vx );
    m_vx = std::max(-m_max_velocity, m_vx);
    m_vx -= 0.2f * m_vx / (0.1f + fabs(m_vx));

    if (fabs(m_vx) < 0.01f) m_vx = 0.0f;
    m_pos_x += delta_time * m_vx;

    if (graphics::getKeyState(graphics::SCANCODE_W) && m_vy == 0.0f) {
        m_vy = -m_accel_vertical;
    }

    m_vy += delta_time * m_gravity;
    m_vy = std::min(m_vy, m_max_velocity);
    m_pos_y += m_vy * delta_time;


    if (m_pos_y >= 8.2f) {
        if (m_vy > 8.0) {
            ReduceLifes();
            m_pos_y = 8.2f;
            m_vy = 0.0f;
        }
        else {
            m_pos_y = 8.2f;
            m_vy = 0.0f;
        }
    }

    if (m_pos_x <= 0.1) {
        m_pos_x = 0.1;
        m_vx = 0.0f;
    }

    if (m_pos_x >= 9.8) {
        m_pos_x = 9.8;
        m_vx = 9.8;
    }
}

void Player::draw() {
        if (!m_sprites.empty()) {
            
        int s = static_cast<int>(fmodf(1000.0f - m_pos_x * 8.0f, m_sprites.size()));
         m_brush_player.texture = m_sprites[s];
            
        }
        graphics::drawRect(m_pos_x, m_pos_y, 1.0f, 1.0f, m_brush_player);
    if (m_state->m_debugging) {
        debugDraw();
    }
}

void Player::debugDraw() {
    m_brush_player_debug.fill_opacity = 0.1f;
   
    SETCOLOR(m_brush_player_debug.fill_color, 0.0f, 1.0f, 0.0f);
    SETCOLOR(m_brush_player_debug.outline_color, 0.2f, 0.2f, 1.0f);
    graphics::drawRect(m_pos_x, m_pos_y, 0.6f, 0.6f, m_brush_player_debug);
}

void Player::addMoney(int amount) {
    m_money += amount;  
}
int Player::getMoney() const {
    return m_money; 
}
int Player::getHundtrets() const {
    return hundtrets;
}

void Player::ReduceLifes() {
    if (getMan()) {
        graphics::playSound(m_state->getFullAssetPath("dying.wav"), 0.5f);
    }
    if (getGolem()) {
        graphics::playSound(m_state->getFullAssetPath("golemdying.wav"), 0.5f);
    }
    if (getRobot()) {
        graphics::playSound(m_state->getFullAssetPath("Robotdying.wav"), 0.5f);
    }
    m_lives--;
}

int Player::getLives() const {
    return m_lives;
}


void Player::addMoneyForBlock(const std::string& blockName) {
    if (blockName == "20_euros.png") {
        addMoney(20);  
    }
    else if (blockName == "50_euros.png") {
        addMoney(50);  
    }
    else if (blockName == "100_euros.png") {
        hundtrets++;
        addMoney(100); 
    }
    else if (blockName == "10_euroes.png") {
        addMoney(10);  
    }
}

void Player::addMeat() {
    meats++;
}
int Player::getMeat() const {
    return meats;
}

float Player::getPosX() const {
    return m_pos_x;  
}

float Player::getPosY() const {
    return m_pos_y;  
}

void Player::setPosX(float x) {
    m_pos_x = x;
}

void Player::setPosY(float y) {
    m_pos_y = y;
}


bool Player::getGolem() const {
    return flagG;
}

bool Player::getMan() const {
    return flagM;
}

bool Player::getRobot() const {
    return flagR;
}

void Player::setGolemF(bool flag) {
    flagG = flag;
}

void Player::setManF(bool flag) {
    flagM = flag;
}

void Player::setRobotF(bool flag) {
    flagR = flag;
}




