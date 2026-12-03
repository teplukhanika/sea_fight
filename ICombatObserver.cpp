#include "ICombatObserver.h"
#include <iostream>
#include <iomanip>

void BattleLoggerObserver::onCombatEvent(int turn, const string& playerName, int x, int y,
    MapLayer layer, ShotResult result, const string& shipName) {
    MoveRecord rec(turn, playerName, x, y, layer, result, shipName);
    logEntries.push_back(rec);
    cout << "  [Observer Log]: " << rec.toString() << "\n";
}

void BattleLoggerObserver::printFullLog() const {
    cout << "\nПовний архів журналу бою\n";
    for (size_t i = 0; i < logEntries.size(); i++) {
        cout << "  " << logEntries[i].toString() << "\n";
    }
}

void BattleLoggerObserver::printFilteredLog(bool onlySuccessfulHits) const {
    cout << "\nЖурнал бою (" << (onlySuccessfulHits ? "Тільки влучання/знищення" : "Усі ходи") << ")\n";
    for (size_t i = 0; i < logEntries.size(); i++) {
        ShotResult r = logEntries[i].getResult();
        if (!onlySuccessfulHits || r == ShotResult::HIT || r == ShotResult::DESTROYED) {
            cout << "  " << logEntries[i].toString() << "\n";
        }
    }
}

void ScoreBoardObserver::onCombatEvent(int turn, const string& playerName, int x, int y,
    MapLayer layer, ShotResult result, const string& shipName) {
    (void)turn; (void)x; (void)y; (void)layer;
    if (result == ShotResult::HIT || result == ShotResult::DESTROYED) {
        playerHits[playerName]++;
    }
    if (result == ShotResult::DESTROYED) {
        playerKills[playerName]++;
        cout << "  [Observer Табло]: " << playerName << " фраг #" << playerKills[playerName]
            << " (потоплено '" << shipName << "')!\n";
    }
}

void ScoreBoardObserver::printScoreBoard() const {
    cout << "\nПідсумок\n";
    for (const auto& p : playerHits) {
        int kills = playerKills.count(p.first) ? playerKills.at(p.first) : 0;
        cout << "  Боєць: " << left << setw(15) << p.first
            << " | Успішних влучань: " << p.second << " | Потоплено кораблів: " << kills << "\n";
    }
}