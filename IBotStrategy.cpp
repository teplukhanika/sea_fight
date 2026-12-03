#include "IBotStrategy.h"

using namespace std;

string LinearScanStrategy::getStrategyName() const {
    return "Лінійне прочісування (Easy)";
}

pair<int, int> LinearScanStrategy::selectTarget(bool visited[10][10]) {
    for (int y = 0; y < 10; y++)
        for (int x = 0; x < 10; x++)
            if (!visited[y][x]) {
                visited[y][x] = true;
                return { x, y };
            }
    return { 0, 0 };
}

string CheckerboardStrategy::getStrategyName() const {
    return "Шахова діагональ (Medium)";
}

pair<int, int> CheckerboardStrategy::selectTarget(bool visited[10][10]) {
    for (int y = 0; y < 10; y++)
        for (int x = 0; x < 10; x++)
            if ((x + y) % 2 == 0 && !visited[y][x]) {
                visited[y][x] = true;
                return { x, y };
            }
    // решта клітинок
    for (int y = 0; y < 10; y++)
        for (int x = 0; x < 10; x++)
            if (!visited[y][x]) {
                visited[y][x] = true;
                return { x, y };
            }
    return { 0, 0 };
}

string SmartTargetHuntStrategy::getStrategyName() const {
    return "Інтелектуальне добивання (Hard)";
}

pair<int, int> SmartTargetHuntStrategy::selectTarget(bool visited[10][10]) {
    // добивання
    while (!priorityTargets.empty()) {
        pair<int, int> pt = priorityTargets.back();
        priorityTargets.pop_back();
        if (pt.first >= 0 && pt.first < 10 && pt.second >= 0 && pt.second < 10 &&
            !visited[pt.second][pt.first]) {
            visited[pt.second][pt.first] = true;
            return pt;
        }
    }
    // пошук
    for (int y = 0; y < 10; y++)
        for (int x = 0; x < 10; x++)
            if ((x + y) % 2 == 0 && !visited[y][x]) {
                visited[y][x] = true;
                return { x, y };
            }
    for (int y = 0; y < 10; y++)
        for (int x = 0; x < 10; x++)
            if (!visited[y][x]) {
                visited[y][x] = true;
                return { x, y };
            }
    return { 0, 0 };
}

void SmartTargetHuntStrategy::onShotResult(int x, int y, ShotResult res) {
    if (res == ShotResult::HIT) {
        priorityTargets.push_back({ x + 1, y });
        priorityTargets.push_back({ x - 1, y });
        priorityTargets.push_back({ x, y + 1 });
        priorityTargets.push_back({ x, y - 1 });
    }
    else if (res == ShotResult::DESTROYED) {
        priorityTargets.clear();
    }
}
