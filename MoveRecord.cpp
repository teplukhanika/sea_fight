#include "MoveRecord.h"

MoveRecord::MoveRecord(int turn, const string& player, int tx, int ty,
    MapLayer l, ShotResult res, const string& ship)
    : turnId(turn), playerName(player), x(tx), y(ty),
    layer(l), result(res), shipName(ship) {
}

ShotResult MoveRecord::getResult() const {
    return result;
}

string MoveRecord::getPlayerName() const {
    return playerName;
}

string MoveRecord::toString() const {
    string r = (result == ShotResult::DESTROYED) ? ("ЗНИЩЕНО '" + shipName + "'") :
        (result == ShotResult::HIT) ? "Влучання" :
        (result == ShotResult::MINE_TRIGGERED) ? "ПІДРИВ МІНИ" : "Промах";
    return "[Хід " + to_string(turnId) + "] " + playerName + " -> (" +
        to_string(x) + "," + to_string(y) + ", шар " +
        to_string(static_cast<int>(layer)) + ") : " + r;
}