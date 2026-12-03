#pragma once
#include <string>
#include <vector>
#include <map>
#include "MapLayer.h"
#include "MoveRecord.h"

using namespace std;


class ICombatObserver {
public:
    virtual ~ICombatObserver() {}
    virtual void onCombatEvent(int turn, const string& playerName, int x, int y,
        MapLayer layer, ShotResult result, const string& shipName) = 0;
};


class BattleLoggerObserver : public ICombatObserver {
private:
    vector<MoveRecord> logEntries;

public:
    void onCombatEvent(int turn, const string& playerName, int x, int y,
        MapLayer layer, ShotResult result, const string& shipName) override;
    void printFullLog() const;
    void printFilteredLog(bool onlySuccessfulHits) const;
};


class ScoreBoardObserver : public ICombatObserver {
private:
    map<string, int> playerHits;
    map<string, int> playerKills;

public:
    void onCombatEvent(int turn, const string& playerName, int x, int y,
        MapLayer layer, ShotResult result, const string& shipName) override;
    void printScoreBoard() const;
};