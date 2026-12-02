#pragma once
#include <string>
#include <vector>
#include "ICombatObserver.h"
#include "AttackAction.h"
#include "FieldManager.h"

using namespace std;

class CombatManager {
private:
    int turnCounter;
    vector<ICombatObserver*> observers;

    void notifyAll(const string& playerName, int x, int y, MapLayer layer, ShotResult result, const string& shipName);

public:
    CombatManager();

    void subscribe(ICombatObserver* obs);
    void autoSurroundDestroyedShip(FieldManager& field, const Ship& ship);

    ShotResult performAttack(const string& attackerName, AttackAction* attack,
        FieldManager& targetField, FieldManager* attackerField,
        int x, int y, MapLayer layer = MapLayer::WATER);

    ShotResult performShot(const string& attackerName, FieldManager& targetField, FieldManager* attackerField,
        int x, int y, MapLayer layer = MapLayer::WATER);
};