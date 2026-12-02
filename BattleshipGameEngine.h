#pragma once
#include "FieldManager.h"
#include "CombatManager.h"
#include "AttackAction.h"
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
    AttackAction* botAttack;
    int activeTurn;

public:
    BattleshipGameEngine(PlayerProfile* p1, PlayerProfile* p2, BotController& b, AttackAction* botAtk);

    FieldManager& getField1();
    FieldManager& getField2();
    CombatManager& getCombat();

    // true = кінець гри
    bool executePlayerShot(AttackAction* attack, int x, int y);
    bool executeBotTurn();

    int getActiveTurn() const;
};
