#include <sgg/graphics.h>
#include "players.h"
#include "Enemy.h"
#include "util.h"
#include "gamestate.h"
#include <iostream>
#include <cstdlib> 

void Base_Level::init(){
}

void Base_Level::checkCollisions() {
    
    for (auto& block : m_blocks) {
        float offset = 0.0f;
        if ((offset = m_state->getPlayer()->intersectDown(block))) {
            m_state->getPlayer()->m_pos_y += offset;
            m_state->getPlayer()->m_vy = 0.0f;
            break;
        }
        if ((offset = m_state->getPlayer()->intersectSideways(block))) {
            m_state->getPlayer()->m_pos_x += offset;
            m_state->getPlayer()->m_vx = 0.0f;
            break;
        }
    }

    
    for (auto& block : m_blocks_invisible) {
        float offset = 0.0f;
        if ((offset = m_state->getPlayer()->intersectDown(block))) {
            m_state->getPlayer()->m_pos_y += offset;
            m_state->getPlayer()->m_vy = 0.0f;
            break;
        }
        if ((offset = m_state->getPlayer()->intersectSideways(block))) {
            m_state->getPlayer()->m_pos_x += offset;
            m_state->getPlayer()->m_vx = 0.0f;
            break;
        }
    }

  
    for (size_t i = 0; i < m_blocks_money.size(); ++i) {
        float offset = 0.0f;
        if ((offset = m_state->getPlayer()->intersectDown(m_blocks_money[i])) ||
            (offset = m_state->getPlayer()->intersectSideways(m_blocks_money[i]))) {
            graphics::playSound(m_state->getFullAssetPath("coin.wav"), 0.5f);
            if (offset == m_state->getPlayer()->intersectDown(m_blocks_money[i]))
                m_state->getPlayer()->m_vy = 0.0f;
            else
                m_state->getPlayer()->m_vx = 0.0f;

            m_state->getPlayer()->addMoneyForBlock(m_blocks_names_money[i]);
            m_blocks_money.erase(m_blocks_money.begin() + i);
            m_blocks_names_money.erase(m_blocks_names_money.begin() + i);
            break;
        }
    }


    for (size_t i = 0; i < m_block_winlife.size(); ++i) {
        float offset = 0.0f;
        if ((offset = m_state->getPlayer()->intersectDown(m_block_winlife[i])) ||
            (offset = m_state->getPlayer()->intersectSideways(m_block_winlife[i]))) {
            graphics::playSound(m_state->getFullAssetPath("meating.wav"), 0.5f);
            if (offset == m_state->getPlayer()->intersectDown(m_block_winlife[i])){
                m_state->getPlayer()->m_vy = 0.0f;
        }else {
             m_state->getPlayer()->m_vx = 0.0f;
        }   
            m_state -> getPlayer() -> addMeat();
            m_block_winlife.erase(m_block_winlife.begin() + i);
            m_block_names_winlife.erase(m_block_names_winlife.begin() + i);
            if (m_state -> getPlayer() ->getMeat() == 3) {
                m_state->getPlayer()->m_lives++;
                m_state ->getPlayer() -> meats = 0;

            }
            break;
        }
    }



    for (size_t i = 0; i < m_blocks_portal.size(); ++i) {
        float offset = 0.0f;
        if ((offset = m_state->getPlayer()->intersectDown(m_blocks_portal[i])) ||
            (offset = m_state->getPlayer()->intersectSideways(m_blocks_portal[i]))) {
            if (m_state->getPlayer()->getHundtrets() != 3) {
                if (i == 1) {
                    graphics::playSound(m_state->getFullAssetPath("lostmusic.wav"), 0.5f);
                    state = EXIT;
                }
            }
            else {
                if (i == 1) {
                    graphics::playSound(m_state->getFullAssetPath("portalsound.wav"), 0.5f);
                    m_state->ChangeLevel();
                }
            }
 
        }
    }


    for (Enemy& e : enemies) {
        for (auto& block : m_blocks) {
            if (e.intersectDown(block) || e.intersectSideways(block)) {
                e.reverseDirection();
                return;
            }
        }
        for (auto& block : m_blocks_invisible) {
            if (e.intersectDown(block) || e.intersectSideways(block)) {
                e.reverseDirection();
                return;
            }
        }
    }



    for (auto& e : enemies) {
        float offset = 0.0f;
        if ((offset = m_state->getPlayer()->intersectDown(e))) {
            m_state->getPlayer()->m_pos_y += offset;
            m_state->getPlayer()->ReduceLifes();
            m_state->getPlayer()->setPosY(8.2);
            m_state->getPlayer()->setPosX(1.1);
            m_state->getPlayer()->m_vy = 0.0f;
        }
        else if ((offset = m_state->getPlayer()->intersectSideways(e))) {
            m_state->getPlayer()->m_pos_x += offset;
            m_state->getPlayer()->ReduceLifes();
            m_state->getPlayer()->setPosY(8.2);
            m_state->getPlayer()->setPosX(1.1);
            m_state->getPlayer()->m_vx = 0.0f;
        }
    }

    for (Dragons& d : drakes) {
        for (auto& block : m_blocks) {
            if (d.intersectDown(block) || d.intersectSideways(block)) {
                d.reverseDirection();
                return;
            }
        }
        for (auto& block : m_blocks_invisible) {
            if (d.intersectDown(block) || d.intersectSideways(block)) {
                d.reverseDirection();
                return;
            }
        }
    }

    for (auto& d : drakes) {
        float offset = 0.0f;
        if ((offset = m_state->getPlayer()->intersect(d))) {
            m_state->getPlayer()->m_pos_y += offset;
            m_state->getPlayer()->ReduceLifes();
            m_state->getPlayer()->setPosY(8.2);
            m_state->getPlayer()->setPosX(1.1);
            m_state->getPlayer()->m_vy = 0.0f;
        }
        else if ((offset = m_state->getPlayer()->intersectSideways(d))) {
            m_state->getPlayer()->m_pos_x += offset;
            m_state->getPlayer()->ReduceLifes();
            m_state->getPlayer()->setPosY(8.2);
            m_state->getPlayer()->setPosX(1.1);
            m_state->getPlayer()->m_vx = 0.0f;
        }
    }
}


Base_Level:: ~Base_Level() {
    for (auto p_gob : m_static_objects)
        if (p_gob) delete p_gob;

    for (auto p_gob : m_dynamic_objects)
        if (p_gob) delete p_gob;
}

//-----------------------------------------------------DRAWS----------------------------------------------

void Base_Level::drawBlock(int i) {
    Box& box = m_blocks[i];
    float x = box.m_pos_x;
    float y = box.m_pos_y;
    m_block_brush.texture = m_state->getFullAssetPath(m_block_names[i]);
    
    graphics::drawRect(x, y, 1.8f * m_block_size, 1.8f * m_block_size, m_block_brush);

 
    if (m_state->m_debugging) {
        graphics::drawRect(x, y, m_block_size, m_block_size, m_block_brush_debug);
    }
}

void Base_Level::drawPortal(int i) {
    Box& box = m_blocks_portal[i];
    float x = box.m_pos_x;
    float y = box.m_pos_y;
    m_block_brush_portal.texture = m_state->getFullAssetPath(m_blocks_names_portal[i]);
    
    graphics::drawRect(x, y, 3.0f * m_block_size, 3.0f * m_block_size, m_block_brush_portal);


    if (m_state->m_debugging) {
        graphics::drawRect(x, y, m_block_size, m_block_size, m_block_brush_portal_debug);
    }
}


void Base_Level::drawWallet() {
    brush_moneytext.outline_opacity = 0.0f;
    brush_moneytext_debug.fill_opacity = 0.1f;
    brush_moneytext.fill_opacity = 1.0f;


    SETCOLOR(m_block_brush_debug.fill_color, 0.2f, 1.0f, 0.1f);
    SETCOLOR(m_block_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);

    graphics::setFont(m_state -> getFullAssetPath("FrostbiteBossFight-dL0Z.ttf"));
    graphics::drawText(m_state->getCanvasWidth() / 8.5, 1.2f, 0.5f, to_string(m_state->getPlayer()->getMoney()), brush_moneytext);
}

void Base_Level::drawBlockinvisible(int i) {
    Box& box = m_blocks_invisible[i];
    float x = box.m_pos_x;
    float y = box.m_pos_y;
    m_block_brush_invisible.texture = m_state->getFullAssetPath(m_block_names_invisible[i]);

    if (m_state->m_debugging){
        graphics::drawRect(x, y, m_block_size, m_block_size, m_block_brush_invisible_debug);
    }
}

void Base_Level::drawBlockMoney(int i) {
    Box& box = m_blocks_money[i];
    float x = box.m_pos_x;
    float y = box.m_pos_y;
    m_block_brush_money.texture = m_state->getFullAssetPath(m_blocks_names_money[i]);
    graphics::drawRect(x, y, 1.8f * m_block_size, 1.8f * m_block_size, m_block_brush_money);

    if (m_state->m_debugging){
        graphics::drawRect(x, y, m_block_size, m_block_size, m_block_brush_money_debug);
    }
}

void Base_Level::drawBlockHearts(int i) {
    Box& box = m_blocks_hearts[i];

    m_block_brush_hearts0.outline_opacity = 0.0f;
    m_block_brush_hearts1.outline_opacity = 0.0f;
    m_block_brush_hearts2.outline_opacity = 0.0f;
    m_block_brush_wallet.outline_opacity = 0.0f;
    m_block_brush_hearts0.texture = m_state->getFullAssetPath(m_blocks_names_hearts[0]);
    m_block_brush_hearts1.texture = m_state->getFullAssetPath(m_blocks_names_hearts[1]);
    m_block_brush_hearts2.texture = m_state->getFullAssetPath(m_blocks_names_hearts[2]);
    m_block_brush_hearts3.texture = m_state->getFullAssetPath(m_blocks_names_hearts[3]);
    m_block_brush_hearts4.texture = m_state->getFullAssetPath(m_blocks_names_hearts[4]);
    m_block_brush_wallet.texture = m_state->getFullAssetPath(m_blocks_names_hearts[5]);
    graphics::drawRect(m_state->getCanvasWidth() / 21.0, 1.0f, 0.8f, 0.8f, m_block_brush_wallet);
    if (m_state->getPlayer()->getLives() == 3) {
        graphics::drawRect(m_state->getCanvasWidth() / 6.5, 0.5f, 0.5f, 0.5f, m_block_brush_hearts0);
        graphics::drawRect(m_state->getCanvasWidth() / 10.0, 0.5f, 0.5f, 0.5f, m_block_brush_hearts1);
        graphics::drawRect(m_state->getCanvasWidth() / 21.0, 0.5f, 0.5f, 0.5f, m_block_brush_hearts2);
        if (m_state->m_debugging) {
            graphics::drawRect(m_state->getCanvasWidth() / 6.5, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
            graphics::drawRect(m_state->getCanvasWidth() / 10.0, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
            graphics::drawRect(m_state->getCanvasWidth() / 21.0, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
        }
    }
    else if (m_state->getPlayer()->getLives() == 2) {
        graphics::drawRect(m_state->getCanvasWidth() / 10.0, 0.5f, 0.5f, 0.5f, m_block_brush_hearts1);
        graphics::drawRect(m_state->getCanvasWidth() / 21.0, 0.5f, 0.5f, 0.5f, m_block_brush_hearts2);
        if (m_state->m_debugging) {
            graphics::drawRect(m_state->getCanvasWidth() / 10.0, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
            graphics::drawRect(m_state->getCanvasWidth() / 21.0, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
        }
    }
    else if (m_state->getPlayer()->getLives() == 1) {
        graphics::drawRect(m_state->getCanvasWidth() / 21.0, 0.5f, 0.5f, 0.5f, m_block_brush_hearts2);
        if (m_state->m_debugging) {
            graphics::drawRect(m_state->getCanvasWidth() / 21.0, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
        }
    }
    else if (m_state->getPlayer()->getLives() == 4) {
        graphics::drawRect(m_state->getCanvasWidth() / 6.5, 0.5f, 0.5f, 0.5f, m_block_brush_hearts0);
        graphics::drawRect(m_state->getCanvasWidth() / 10.0, 0.5f, 0.5f, 0.5f, m_block_brush_hearts1);
        graphics::drawRect(m_state->getCanvasWidth() / 21.0, 0.5f, 0.5f, 0.5f, m_block_brush_hearts2);
        graphics::drawRect(m_state->getCanvasWidth() / 5.0, 0.5f, 0.5f, 0.5f, m_block_brush_hearts3);
        if (m_state->m_debugging) {
            graphics::drawRect(m_state->getCanvasWidth() / 6.5, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
            graphics::drawRect(m_state->getCanvasWidth() / 10.0, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
            graphics::drawRect(m_state->getCanvasWidth() / 21.0, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
            graphics::drawRect(m_state->getCanvasWidth() / 5.0, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
        }
    }
    else if (m_state->getPlayer()->getLives() == 5) {
        graphics::drawRect(m_state->getCanvasWidth() / 6.5, 0.5f, 0.5f, 0.5f, m_block_brush_hearts0);
        graphics::drawRect(m_state->getCanvasWidth() / 10.0, 0.5f, 0.5f, 0.5f, m_block_brush_hearts1);
        graphics::drawRect(m_state->getCanvasWidth() / 21.0, 0.5f, 0.5f, 0.5f, m_block_brush_hearts2);
        graphics::drawRect(m_state->getCanvasWidth() / 5.0, 0.5f, 0.5f, 0.5f, m_block_brush_hearts3);
        graphics::drawRect(m_state->getCanvasWidth() /  4, 0.5f, 0.5f, 0.5f, m_block_brush_hearts4);
        if (m_state->m_debugging) {
            graphics::drawRect(m_state->getCanvasWidth() / 6.5, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
            graphics::drawRect(m_state->getCanvasWidth() / 10.0, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
            graphics::drawRect(m_state->getCanvasWidth() / 21.0, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
            graphics::drawRect(m_state->getCanvasWidth() / 5.0, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
            graphics::drawRect(m_state->getCanvasWidth() / 4, 0.5, m_block_size, m_block_size, m_block_brush_hearts_debug);
        }
    }
}


void Base_Level::drawWinLife(int i) {
    Box& box = m_block_winlife[i];
    float x = box.m_pos_x;
    float y = box.m_pos_y;
    m_block_brush_winlife.texture = m_state->getFullAssetPath(m_block_names_winlife[i]);
    graphics::drawRect(x, y, 1.8f * m_block_size, 1.8f * m_block_size, m_block_brush_winlife);

    if (m_state->m_debugging) {
        graphics::drawRect(x, y, m_block_size, m_block_size, m_block_brush_winlife_debug);
    }
}

void Base_Level::draw() {

    if (state == STARTING) {
        if (m_state->counter > 1) {
            state = PLAYING;
        }
        drawIntro();
    }
    else if (state == PLAYING) {
        drawLevel();
    }
    else if (state == HELPING) {
        drawHelp();
    }
    else if (state == MUSIC) {
        drawMusic();
    }
    else if (state == CHOOSE) {
        drawChoose();
    }
    else if (state == EXIT) {
        drawExitWindow();
    }
    else if (state == WIN) {
        drawWIN();
    }
}


void Base_Level::drawIntro() {
    graphics::Brush BrushStartscr;
    BrushStartscr.texture = m_state->getFullAssetPath("intro_background.png");
    graphics::drawRect(5.0f, 5.0f, 10.0f, 10.0f, BrushStartscr);


}

void Base_Level::drawWIN() {
    graphics::Brush BrushStartscr;
    BrushStartscr.texture = m_state->getFullAssetPath("win.png");
    graphics::drawRect(5.0f, 5.0f, 10.0f, 10.0f, BrushStartscr);
}

void Base_Level::drawLevel(){
}

void Base_Level::drawHelp() {
    graphics::Brush BrushHelpscr;
    BrushHelpscr.texture = m_state->getFullAssetPath("helpimage.png");
    graphics::drawRect(5.0f, 5.0f, 10.0f, 10.0f, BrushHelpscr);
}


void Base_Level::drawMusic() {
    graphics::Brush BrushMusicscr;
    BrushMusicscr.texture = m_state->getFullAssetPath("music_settings.png");

    graphics::drawRect(5.0f, 5.0f, 10.0f, 10.0f, BrushMusicscr);

    if (graphics::getKeyState(graphics::SCANCODE_1)) {
        graphics::playSound(m_state->getFullAssetPath("spinning.wav"), 0.5f);
    }
    if (graphics::getKeyState(graphics::SCANCODE_2)) {
        graphics::playSound(m_state->getFullAssetPath("actiongame.wav"), 0.5f);
    }
}

void Base_Level::drawChoose() {
    graphics::Brush BrushMusicscr;
    BrushMusicscr.texture = m_state->getFullAssetPath("choosebutton.png");
    graphics::drawRect(5.0f, 5.0f, 10.0f, 10.0f, BrushMusicscr);
    if (graphics::getKeyState(graphics::SCANCODE_1)) {
        graphics::playSound(m_state->getFullAssetPath("golemsound.wav"), 0.5f);
        m_state->getPlayer()->setGolemF(true);
        m_state->getPlayer()->setRobotF(false);
        m_state->getPlayer()->setManF(false);
    }

    if (graphics::getKeyState(graphics::SCANCODE_2)) {
        graphics::playSound(m_state->getFullAssetPath("minipekka.wav"), 0.5f);
        m_state->getPlayer()->setGolemF(false);
        m_state->getPlayer()->setRobotF(true);
        m_state->getPlayer()->setManF(false);
    }

    if (graphics::getKeyState(graphics::SCANCODE_3)) {
        graphics::playSound(m_state->getFullAssetPath("mansoound.wav"), 0.5f);
        m_state->getPlayer()->setGolemF(false);
        m_state->getPlayer()->setRobotF(false);
        m_state->getPlayer()->setManF(true);
    }

}


void Base_Level::drawExitWindow() {
    graphics::Brush BrushExitscr;
    BrushExitscr.texture = m_state->getFullAssetPath("fail.png");
    graphics::drawRect(5.0f, 5.0f, 10.0f, 10.0f, BrushExitscr);
}

//--------------------------- UPDATES------------------------------------------------------------------------

void Base_Level::update(float dt) {

    if (state == STARTING) {
        if (m_state->counter > 1) {
            state = PLAYING;
        }
        updateIntro();
    }
    else if (state == HELPING) {
        updateHelp();
    }
    else if (state == PLAYING) {
        updateLevel(dt);
    }
    else if (state == MUSIC) {
        updateMusic();
    }
    else if (state == CHOOSE) {
        updateChoose();
    }
    else if (state == EXIT) {
        updateExitWindow();
    }
    else if (state == WIN) {
        updateWIN();
    }

}




void Base_Level::updateWIN() {
    if (graphics::getKeyState(graphics::SCANCODE_SPACE)) {
        m_state->init();
        m_state->counter = 0;
        m_state->ChangeLevel();
        state = STARTING;
    }
    else if (graphics::getKeyState(graphics::SCANCODE_E)) {
        exit(EXIT_FAILURE);
    }
}

void Base_Level::updateIntro() {

    if (graphics::getKeyState(graphics::SCANCODE_RETURN)) {
        if (m_state -> getPlayer() ->getGolem() || m_state->getPlayer()->getMan() || m_state->getPlayer()->getRobot()) {
            state = PLAYING;
        }
        else {
            graphics::playSound(m_state->getFullAssetPath("choosefighter.wav"), 0.5f);
            state = STARTING;
        }
    }
    if (graphics::getKeyState(graphics::SCANCODE_H)) {

        state = HELPING;
    }
    if (graphics::getKeyState(graphics::SCANCODE_M)) {
        state = MUSIC;
    }
    if (graphics::getKeyState(graphics::SCANCODE_C)) {
        state = CHOOSE;
    }
}

void Base_Level::updateHelp() {

    if (graphics::getKeyState(graphics::SCANCODE_SPACE)) {

        state = STARTING;
    }
    else {
        state = HELPING;
    }
}

void Base_Level::updateLevel(float dt) {

    if (m_state->getPlayer()->isActive())
        m_state->getPlayer()->update(dt);

    for (auto& enemy : enemies) {
        enemy.update(dt);
    }

    for (auto& dr : drakes) {
        dr.update(dt);
    }

    if (m_state -> getPlayer() -> getLives() == 0) {
        graphics::playSound(m_state->getFullAssetPath("lostmusic.wav"), 0.5f);
        state = EXIT;
    }

    if (m_state->getPlayer()->getMoney() >= 1000) {
        graphics::playSound(m_state->getFullAssetPath("victory.wav"), 0.5f);
        state = WIN;
    }
    checkCollisions();

    GameObject::update(dt);
}

void Base_Level::updateMusic() {
    if (graphics::getKeyState(graphics::SCANCODE_SPACE)) {

        state = STARTING;
    }
    else
        state = MUSIC;
}

void Base_Level::updateChoose() {
    if (graphics::getKeyState(graphics::SCANCODE_SPACE)) {
        state = STARTING;
    }
    else
        state = CHOOSE;
}

void Base_Level::updateExitWindow() {

    if (graphics::getKeyState(graphics::SCANCODE_SPACE)) {
        m_state->init();
        m_state->counter = 0;
        m_state->ChangeLevel();
        state = STARTING;
    }
    else if (graphics::getKeyState(graphics::SCANCODE_E)) {
        exit(EXIT_FAILURE);
    }
}
    


