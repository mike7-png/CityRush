#include "level.h"
#include <sgg/graphics.h>
#include "players.h"
#include "Enemy.h"
#include "util.h"
#include "gamestate.h"
#include <iostream>
#include <cstdlib>

void  Second_level::init() {

    m_blocks.clear();
    m_blocks_hearts.clear();
    m_blocks_invisible.clear();
    m_blocks_money.clear();
    m_blocks_names_hearts.clear();
    m_blocks_names_money.clear();
    m_block_winlife.clear();
    m_block_names_winlife.clear();


    for (auto p_gob : m_static_objects)
        if (p_gob) p_gob->init();

    for (auto p_gob : m_dynamic_objects)
        if (p_gob) p_gob->init();


    graphics::Brush brush;
    brush.texture = m_state->getFullAssetPath("london.png");
    graphics::drawRect(5.0f, 5.0f, 10.0f, 10.0f, brush);

    //-----------------------PORTALS--------------------------------------

    m_blocks_portal.push_back(Box(1.1, 8.2, 1.0f, 1.0f));
    m_blocks_portal.push_back(Box(9.18, 8.2, 1.0f, 1.0f));

    m_blocks_names_portal.push_back("Aportal.png");
    m_blocks_names_portal.push_back("portal.png");


    m_block_brush_portal.outline_opacity = 0.0f;
    m_block_brush_portal_debug.fill_opacity = 0.1f;
    m_block_brush_portal.fill_opacity = 1.0f;
    SETCOLOR(m_block_brush_portal_debug.fill_color, 0.2f, 1.0f, 0.1f);
    SETCOLOR(m_block_brush_portal_debug.outline_color, 0.3f, 1.0f, 0.2f);



    //-------------------blocks--------------------------------------


    m_blocks.push_back(Box(3.0, 8.2, m_block_size, m_block_size));
    m_blocks.push_back(Box(3.0, 7.7, m_block_size, m_block_size));
    m_blocks.push_back(Box(7.5, 8.2, m_block_size, m_block_size));
    m_blocks.push_back(Box(7.5, 7.7, m_block_size, m_block_size));
    m_blocks.push_back(Box(4.5, 6.0, m_block_size, m_block_size));
    m_blocks.push_back(Box(8.2, 3.5, m_block_size, m_block_size));





    m_block_names.push_back("block1.png");
    m_block_names.push_back("block1.png");
    m_block_names.push_back("block1.png");
    m_block_names.push_back("block1.png");
    m_block_names.push_back("block1.png");
    m_block_names.push_back("block1.png");


    m_block_brush.outline_opacity = 0.0f;
    m_block_brush_debug.fill_opacity = 0.1f;
    m_block_brush.fill_opacity = 1.0f;
    SETCOLOR(m_block_brush_debug.fill_color, 0.2f, 1.0f, 0.1f);
    SETCOLOR(m_block_brush_debug.outline_color, 0.3f, 1.0f, 0.2f);

    //------------------------------INVISIBLE---------------------------------------------------------

    m_blocks_invisible.push_back(Box(6.2, 5, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(5.1, 3, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(2.5, 5, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(0.3, 3, m_block_size, m_block_size));
    m_blocks_invisible.push_back(Box(2.3, 3.5, m_block_size, m_block_size));
 

    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");
    m_block_names_invisible.push_back("");


    m_block_brush_invisible.outline_opacity = 0.0f;
    m_block_brush_invisible_debug.fill_opacity = 1.0f;
    m_block_brush_invisible.fill_opacity = 0.0f;
    SETCOLOR(m_block_brush_invisible_debug.fill_color, 1.0f, 0.0f, 0.0f);  // Κόκκινο χρώμα για το fill
    SETCOLOR(m_block_brush_invisible_debug.outline_color, 1.0f, 0.2f, 0.2f);  // Κόκκινο outline με λίγο πιο ανοιχτό χρώμα

    //--------------------------------money----------------------------------------------

 
    m_blocks_money.push_back(Box(6.2, 4.5, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(5.1, 2.2, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(2.5, 4.5, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(3.0, 6.9, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(1.0, 2.0, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(2.5, 3.2, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(4.4, 8.2, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(6.0, 8.2, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(8.2, 6.87, m_block_size / 2, m_block_size / 2));
    m_blocks_money.push_back(Box(8.2, 3.2, m_block_size / 2, m_block_size / 2));

    m_blocks_names_money.push_back("20_euros.png");
    m_blocks_names_money.push_back("10_euroes.png");
    m_blocks_names_money.push_back("10_euroes.png");
    m_blocks_names_money.push_back("20_euros.png");
    m_blocks_names_money.push_back("10_euroes.png");
    m_blocks_names_money.push_back("10_euroes.png");
    m_blocks_names_money.push_back("100_euros.png");
    m_blocks_names_money.push_back("100_euros.png");
    m_blocks_names_money.push_back("50_euros.png");
    m_blocks_names_money.push_back("100_euros.png");




    m_block_brush_money.outline_opacity = 0.0f;
    m_block_brush_money_debug.fill_opacity = 0.1f;
    m_block_brush_money.fill_opacity = 1.0f;


    SETCOLOR(m_block_brush_money_debug.fill_color, 0.0f, 0.0f, 1.0f);
    SETCOLOR(m_block_brush_money_debug.outline_color, 0.2f, 0.2f, 1.0f);


    //--------------------------meat--------------------------------------

    m_block_winlife.push_back(Box(8.3, 8.2, m_block_size * 0.75, m_block_size * 0.75));
    m_block_winlife.push_back(Box(4.6, 5.2, m_block_size * 0.75, m_block_size * 0.75));
    m_block_winlife.push_back(Box(3.63, 3.87, m_block_size * 0.75, m_block_size * 0.75));

    m_block_names_winlife.push_back("meat.png");
    m_block_names_winlife.push_back("meat.png");
    m_block_names_winlife.push_back("meat.png");

    m_block_brush_winlife.outline_opacity = 0.0f;
    m_block_brush_winlife_debug.fill_opacity = 0.1f;
    m_block_brush_winlife.fill_opacity = 1.0f;


    SETCOLOR(m_block_brush_winlife_debug.fill_color, 0.0f, 0.0f, 1.0f);
    SETCOLOR(m_block_brush_winlife_debug.outline_color, 0.2f, 0.2f, 1.0f);


    //----------------------------hearts------------------------------------------------------


    m_blocks_hearts.push_back(Box(2 * m_block_size, m_block_size, 2 * m_block_size, 2 * m_block_size));
    m_blocks_hearts.push_back(Box(3 * m_block_size, m_block_size, 2 * m_block_size, 2 * m_block_size));
    m_blocks_hearts.push_back(Box(4 * m_block_size, m_block_size, 2 * m_block_size, 2 * m_block_size));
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



    enemies.emplace_back(4.0f, 8.2f, 1.0f, 1.0f, "ninja_walking1.png");
    enemies.emplace_back(5.9f, 8.2f, 1.0f, 1.0f, "ninja_walking1.png");
    enemies.emplace_back(8.3f, 6.87f, 1.0f, 1.0f, "ninja_walking1.png");
    for (int i = 0; i < enemies.size(); i++) {
        enemies[i].init();
    }

    drakes.emplace_back(1.5f, 2.0f, 1.3f, 1.3f, "Dragon1.png");
    drakes.emplace_back(8.0f, 1.5f, 1.3f, 1.3f, "Dragon1.png");
    for (int i = 0; i < drakes.size(); i++) {
        drakes[i].init();
    }

    
}


Second_level:: ~Second_level() {
    for (auto p_gob : m_static_objects)
        if (p_gob) delete p_gob;

    for (auto p_gob : m_dynamic_objects)
        if (p_gob) delete p_gob;
}

void Second_level::drawLevel(){

    graphics::Brush brush;
    brush.texture = m_state->getFullAssetPath("london.png");
    graphics::drawRect(5.0f, 5.0f, 10.0f, 10.0f, brush);

    if (m_state->getPlayer()->isActive()) {
        m_state->getPlayer()->draw();
    }

    for (auto enemy : enemies) {
        enemy.draw();
    }

    for (auto drakes : drakes) {
        drakes.draw();
    }
    drawWallet();
    size_t limit = std::min(m_blocks.size(), m_block_names.size());
    for (size_t i = 0; i < limit; i++) {
        drawBlock(i);
    }

    size_t limit_inv = std::min(m_blocks_invisible.size(), m_block_names_invisible.size());
    for (size_t i = 0; i < limit_inv; i++){
        drawBlockinvisible(i);
    }

    size_t limit_money = std::min(m_blocks_money.size(), m_blocks_names_money.size());
    for (size_t i = 0; i < limit_money; i++)
    {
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

