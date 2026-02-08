#include "level.h"
#include <sgg/graphics.h>
#include "players.h"
#include "Enemy.h"
#include "util.h"
#include "gamestate.h"
#include <iostream>
#include <cstdlib> 


void Level::init() {

    m_blocks.clear();
    m_blocks_hearts.clear();
    m_blocks_invisible.clear();
    m_blocks_money.clear();
    m_blocks_names_hearts.clear();
    m_blocks_names_money.clear();


    for (auto p_gob : m_static_objects)
        if (p_gob) p_gob->init();

    for (auto p_gob : m_dynamic_objects)
        if (p_gob) p_gob->init();


    graphics::Brush brush;
    brush.texture = m_state->getFullAssetPath("paris1st.png");
    graphics::drawRect(5.0f, 5.0f, 10.0f, 10.0f, brush);
  
    //-----------------------PORTALS--------------------------------------

    m_blocks_portal.push_back(Box(1.0, 8.2, 4.0f, 4.0f));
    m_blocks_portal.push_back(Box(9.18, 8.2, 1.0f, 1.0f));

    m_blocks_names_portal.push_back("Aportal.png");
    m_blocks_names_portal.push_back("portal.png");


    m_block_brush_portal.outline_opacity = 0.0f;
    m_block_brush_portal_debug.fill_opacity = 0.1f;
    m_block_brush_portal.fill_opacity = 1.0f;
    SETCOLOR(m_block_brush_portal_debug.fill_color, 0.2f, 1.0f, 0.1f);
    SETCOLOR(m_block_brush_portal_debug.outline_color, 0.3f, 1.0f, 0.2f);

    //-------------------blocks--------------------------------------

   
    m_blocks.push_back(Box(5.4, 8.0, m_block_size, m_block_size));
    m_blocks.push_back(Box(5.2, 6, m_block_size, m_block_size));
    m_blocks.push_back(Box(3.37, 5.6, m_block_size, m_block_size));
    m_blocks.push_back(Box(3.37, 5.1, m_block_size, m_block_size));
    m_blocks.push_back(Box(1.3, 3.2, m_block_size, m_block_size));
    m_blocks.push_back(Box(2.95, 2.0, m_block_size, m_block_size));
    m_blocks.push_back(Box(10.0 - 3.37, 5.6, m_block_size, m_block_size));
    m_blocks.push_back(Box(10.0 - 3.37, 5.1, m_block_size, m_block_size));
    m_blocks.push_back(Box(8.7, 3.2, m_block_size, m_block_size));
    m_blocks.push_back(Box(7.05, 2.0, m_block_size, m_block_size));


    

    m_block_names.push_back("block.png");
    m_block_names.push_back("block.png");
    m_block_names.push_back("block.png");
    m_block_names.push_back("block.png");
    m_block_names.push_back("block.png");
    m_block_names.push_back("block.png");
    m_block_names.push_back("block.png");
    m_block_names.push_back("block.png");
    m_block_names.push_back("block.png");
    m_block_names.push_back("block.png");


    m_block_brush.outline_opacity = 0.0f;
    m_block_brush_debug.fill_opacity = 0.1f;
    m_block_brush.fill_opacity = 1.0f;
    SETCOLOR(m_block_brush_debug.fill_color, 0.2f, 1.0f, 0.1f);
    SETCOLOR(m_block_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);

    //------------------------------INVISIBLE---------------------------------------------------------


    m_blocks_invisible.push_back(Box(5.24, 1.0f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(3.37, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(2.8, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(2.3, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(1.8, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(1.4, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(1.2, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(0.8, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(0.6, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(0.3, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(0.1, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(10.0 - 2.8, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(10.0 - 2.3, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(10.0 - 1.8, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(10.0 - 1.4, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(10.0 - 1.2, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(10.0 - 0.8, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(10.0 - 0.6, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(10.0 - 0.3, 6.2f, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(10.0 - 0.1, 6.2f, m_block_size, m_block_size));


    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
 


    m_block_brush_invisible.outline_opacity = 0.0f;
    m_block_brush_invisible_debug.fill_opacity = 1.0f;
    m_block_brush_invisible.fill_opacity = 0.0f;
    SETCOLOR(m_block_brush_invisible_debug.fill_color, 1.0f, 0.0f, 0.0f);  
    SETCOLOR(m_block_brush_invisible_debug.outline_color, 1.0f, 0.2f, 0.2f);  

    //--------------------------------money----------------------------------------------

    m_blocks_money.push_back(Box(5.24, 0.5, m_block_size/2, m_block_size/2));
    m_blocks_money.push_back(Box(5.37, 7.0, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(2.95, 1.4, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(5.2, 5, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(3.33, 4.05, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(0.5, 5.45, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(1.30, 2.7, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(9.5, 5.45, m_block_size / 2, m_block_size / 2));

    



    m_blocks_names_money.push_back("100_euros.png");
    m_blocks_names_money.push_back("20_euros.png");
    m_blocks_names_money.push_back("50_euros.png");
    m_blocks_names_money.push_back("10_euroes.png");
    m_blocks_names_money.push_back("10_euroes.png");
    m_blocks_names_money.push_back("100_euros.png");
    m_blocks_names_money.push_back("20_euros.png");
    m_blocks_names_money.push_back("100_euros.png");


    m_block_brush_money.outline_opacity = 0.0f;
    m_block_brush_money_debug.fill_opacity = 0.1f;
    m_block_brush_money.fill_opacity = 1.0f;


    SETCOLOR(m_block_brush_money_debug.fill_color, 0.0f, 0.0f, 1.0f);
    SETCOLOR(m_block_brush_money_debug.outline_color, 0.2f, 0.2f, 1.0f);

    //---------------------------winlife-------------------------------------

   m_block_winlife.push_back(Box(8.32, 2.45f, m_block_size * 0.75, m_block_size * 0.75));
   m_block_winlife.push_back(Box(7.2, 5.4f, m_block_size*0.75, m_block_size * 0.75));
   m_block_winlife.push_back(Box(2.7, 5.4f, m_block_size * 0.75, m_block_size * 0.75));

    m_block_names_winlife.push_back("meat.png");
    m_block_names_winlife.push_back("meat.png");
    m_block_names_winlife.push_back("meat.png");

    m_block_brush_winlife.outline_opacity = 0.0f;
    m_block_brush_winlife_debug.fill_opacity = 0.1f;
    m_block_brush_winlife.fill_opacity = 1.0f;


    SETCOLOR(m_block_brush_winlife_debug.fill_color, 0.0f, 0.0f, 1.0f);
    SETCOLOR(m_block_brush_winlife_debug.outline_color, 0.2f, 0.2f, 1.0f);



    //----------------------------hearts------------------------------------------------------


    m_blocks_hearts.push_back(Box(2 * m_block_size,  m_block_size, 2*m_block_size, 2*m_block_size));
    m_blocks_hearts.push_back(Box(3 * m_block_size,  m_block_size, 2*m_block_size, 2*m_block_size));
    m_blocks_hearts.push_back(Box(4 * m_block_size,  m_block_size, 2*m_block_size, 2*m_block_size));

    m_blocks_hearts.push_back(Box(2 * m_block_size, m_block_size, 2 * m_block_size, 2 * m_block_size));
    m_blocks_hearts.push_back(Box(3 * m_block_size, m_block_size, 2 * m_block_size, 2 * m_block_size));
    m_blocks_hearts.push_back(Box(4 * m_block_size, m_block_size, 2 * m_block_size, 2 * m_block_size));



    m_blocks_names_hearts.push_back("live.png");
    m_blocks_names_hearts.push_back("live.png");
    m_blocks_names_hearts.push_back("live.png");
    m_blocks_names_hearts.push_back("live.png");
    m_blocks_names_hearts.push_back("live.png");
    m_blocks_names_hearts.push_back("wallet.png");

    m_block_brush_hearts.outline_opacity = 0.0f;
    m_block_brush_hearts_debug.fill_opacity = 0.1f;
    m_block_brush_hearts.fill_opacity = 1.0f;


    SETCOLOR(m_block_brush_hearts_debug.fill_color, 0.0f, 0.0f, 1.0f);
    SETCOLOR(m_block_brush_hearts_debug.outline_color, 0.2f, 0.2f, 1.0f);

    

    //------------------------------enemies---------------------------------------------------



    enemies.emplace_back(1.5f, 5.4f, 1.0f, 1.0f, "ninja_walking1.png");
    enemies.emplace_back(8.0f, 5.4f, 1.0f, 1.0f, "ninja_walking1.png");
    for (int i = 0; i < enemies.size(); i++) {
        enemies[i].init();
    }
}


Level:: ~Level() {
    for (auto p_gob : m_static_objects)
        if (p_gob) delete p_gob;

    for (auto p_gob : m_dynamic_objects)
        if (p_gob) delete p_gob;
}

void Level::drawLevel() {

    drawWallet();

    graphics::Brush brush;
    brush.texture = m_state->getFullAssetPath("paris1st.png");
    graphics::drawRect(5.0f, 5.0f, 10.0f, 10.0f, brush);

    if (m_state->getPlayer()->isActive()) {
        m_state->getPlayer()->draw();
    }

    for (auto enemy : enemies) {
        enemy.draw();
    }

    size_t limit = std::min(m_blocks.size(), m_block_names.size());
    for (size_t i = 0; i < limit; i++) {
        drawBlock(i);
    }

    size_t limit_inv = std::min(m_blocks_invisible.size(), m_block_names_invisible.size());
    for (size_t i = 0; i < limit_inv; i++){
        drawBlockinvisible(i);
    }


    size_t limit_money = std::min(m_blocks_money.size(), m_blocks_names_money.size());
    for (size_t i = 0; i < limit_money; i++){
        drawBlockMoney(i);
    }


    size_t limit_hearts = std::min(m_blocks_hearts.size(), m_blocks_names_hearts.size());
    for (size_t i = 0; i < limit_hearts; i++){
        drawBlockHearts(i);
    }

    size_t limit_wins = std::min(m_block_winlife.size(), m_block_names_winlife.size());
    for (size_t i = 0; i < limit_wins; i++) {
        drawWinLife(i);
    }

    size_t limit_portal = std::min(m_blocks_portal.size(), m_blocks_names_portal.size());
    for (size_t i = 0; i < limit_portal; i++) {
        drawPortal(i);
    }
    
}







