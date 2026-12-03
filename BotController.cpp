#include "BotController.h"
#include <iostream>

using namespace std;

BotController::BotController(IBotStrategy* initStrategy) : currentStrategy(initStrategy) {
    reset();
}

void BotController::reset() {
    for (int y = 0; y < 10; y++)
        for (int x = 0; x < 10; x++)
            visited[y][x] = false;
}

void BotController::setStrategy(IBotStrategy* newStrategy) {
    currentStrategy = newStrategy;
    cout << "[BotController (Strategy)]: Стратегію ШІ перемкнено на -> "
        << currentStrategy->getStrategyName() << "\n";
}

pair<int, int> BotController::makeMove() {
    pair<int, int> coords = currentStrategy->selectTarget(visited);
    cout << "[BotController (" << currentStrategy->getStrategyName() << ")]: Обрав ціль ("
        << coords.first << "," << coords.second << ")\n";
    return coords;
}

void BotController::reportResult(int x, int y, ShotResult res) {
    currentStrategy->onShotResult(x, y, res);
}
