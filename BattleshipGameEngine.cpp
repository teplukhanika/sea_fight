#include "BattleshipGameEngine.h"
#include <iostream>

using namespace std;

BattleshipGameEngine::BattleshipGameEngine(PlayerProfile* p1, PlayerProfile* p2, BotController& b, AttackAction* botAtk)
    : player1(p1), player2(p2), bot(b), botAttack(botAtk), activeTurn(1) {
}

FieldManager& BattleshipGameEngine::getField1() { return field1; }
FieldManager& BattleshipGameEngine::getField2() { return field2; }
CombatManager& BattleshipGameEngine::getCombat() { return combat; }

bool BattleshipGameEngine::executePlayerShot(AttackAction* attack, int x, int y) {
    ShotResult res = combat.executeAttack(1, attack, field2, &field1, x, y);

    if (field2.areAllShipsDestroyed()) {
        cout << "\n**************************************************************\n";
        cout << " ПЕРЕМОГА! Гравець " << player1->getName() << " знищив увесь флот противника!\n";
        cout << "**************************************************************\n";
        player1->recordWin();
        player2->recordLoss();
        return true;
    }
    if (res == ShotResult::MISS || res == ShotResult::MINE_TRIGGERED) {
        field2.updateMovingShips();
        activeTurn = 2;
    }
    return false;
}

bool BattleshipGameEngine::executeBotTurn() {
    pair<int, int> target = bot.makeMove();
    ShotResult res = combat.executeAttack(2, botAttack, field1, &field2, target.first, target.second);
    bot.reportResult(target.first, target.second, res);

    if (field1.areAllShipsDestroyed()) {
        cout << "\n**************************************************************\n";
        cout << " ПОРАЗКА! ШІ " << player2->getName() << " знищив увесь ваш флот!\n";
        cout << "**************************************************************\n";
        player2->recordWin();
        player1->recordLoss();
        return true;
    }
    if (res == ShotResult::MISS || res == ShotResult::MINE_TRIGGERED) {
        field1.updateMovingShips();
        activeTurn = 1;
    }
    return false;
}

int BattleshipGameEngine::getActiveTurn() const { return activeTurn; }
