#pragma once
#include <utility>
#include "IBotStrategy.h"

class BotController {
private:
    IBotStrategy* currentStrategy;
    bool visited[10][10];

public:
    explicit BotController(IBotStrategy* initStrategy);

    void reset();
    void setStrategy(IBotStrategy* newStrategy);
    std::pair<int, int> makeMove();
    void reportResult(int x, int y, ShotResult res);
};
