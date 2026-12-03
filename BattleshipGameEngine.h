#pragma once
#include "MapLayer.h"
#include "FieldManager.h"
#include "CombatManager.h"
#include "PlayerProfile.h"
#include "BotController.h"

class BattleshipGameEngine {
private:
    PlayerProfile* player1;
    PlayerProfile* player2;
    FieldManager field1;
    FieldManager field2;
    CombatManager combat;
    BotController& bot;
    int activeTurn;

public:
    BattleshipGameEngine(PlayerProfile* p1, PlayerProfile* p2, BotController& b);

    FieldManager& getField1();
    FieldManager& getField2();
    CombatManager& getCombat();

    // true = кінець гри
    bool executePlayerShot(int x, int y, MapLayer layer = MapLayer::WATER);
    bool executeBotTurn();

    int getActiveTurn() const;
};
