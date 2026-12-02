#include "CombatManager.h"

CombatManager::CombatManager() : turnCounter(1) {}

void CombatManager::notifyAll(const string& playerName, int x, int y, MapLayer layer, ShotResult result, const string& shipName) {
    for (size_t i = 0; i < observers.size(); i++) {
        observers[i]->onCombatEvent(turnCounter, playerName, x, y, layer, result, shipName);
    }
    turnCounter++;
}

void CombatManager::subscribe(ICombatObserver* obs) {
    observers.push_back(obs);
}

void CombatManager::autoSurroundDestroyedShip(FieldManager& field, const Ship& ship) {
    vector<pair<int, int>> cells = ship.getOccupiedCells();
    for (size_t i = 0; i < cells.size(); i++) {
        for (int dy = -1; dy <= 1; dy++) {
            for (int dx = -1; dx <= 1; dx++) {
                field.markCellAround(cells[i].first + dx, cells[i].second + dy, ship.getLayer());
            }
        }
    }
}

ShotResult CombatManager::performAttack(const string& attackerName, AttackAction* attack,
    FieldManager& targetField, FieldManager* attackerField,
    int x, int y, MapLayer layer) {
    Ship* destroyed = nullptr;
    int st = attack->execute(targetField, attackerField, x, y, &destroyed);

    ShotResult res = (st == 3) ? ShotResult::MINE_TRIGGERED :
        (st == 2) ? ShotResult::DESTROYED :
        (st == 1) ? ShotResult::HIT : ShotResult::MISS;

    string dName = destroyed ? destroyed->getName() : "";
    notifyAll(attackerName, x, y, layer, res, dName);

    if (res == ShotResult::DESTROYED && destroyed != nullptr) {
        autoSurroundDestroyedShip(targetField, *destroyed);
    }
    return res;
}

ShotResult CombatManager::performShot(const string& attackerName, FieldManager& targetField, FieldManager* attackerField,
    int x, int y, MapLayer layer) {
    if (layer == MapLayer::UNDERWATER) {
        DepthChargeAttack atk;
        return performAttack(attackerName, &atk, targetField, attackerField, x, y, layer);
    }
    else if (layer == MapLayer::AIR) {
        AntiAirAttack atk;
        return performAttack(attackerName, &atk, targetField, attackerField, x, y, layer);
    }
    else {
        SingleShotAttack atk;
        return performAttack(attackerName, &atk, targetField, attackerField, x, y, layer);
    }
}