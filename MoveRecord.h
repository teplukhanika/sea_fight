#pragma once
#include <string>
#include "MapLayer.h"

using namespace std;

enum class ShotResult { MISS, HIT, DESTROYED, MINE_TRIGGERED };

class MoveRecord {
private:
    int turnId;
    string playerName;
    int x, y;
    MapLayer layer;
    ShotResult result;
    string shipName;

public:
    MoveRecord(int turn, const string& player, int tx, int ty,
        MapLayer l, ShotResult res, const string& ship = "");

    ShotResult getResult() const;
    string getPlayerName() const;
    string toString() const;
};