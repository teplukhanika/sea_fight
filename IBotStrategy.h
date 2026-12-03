#pragma once
#include <string>
#include <utility>
#include <vector>
#include "CombatManager.h"

// Патерн Strategy
class IBotStrategy {
public:
    virtual ~IBotStrategy() {}
    virtual std::string getStrategyName() const = 0;
    virtual std::pair<int, int> selectTarget(bool visited[10][10]) = 0;
    virtual void onShotResult(int x, int y, ShotResult res) {}
};

// Easy
class LinearScanStrategy : public IBotStrategy {
public:
    std::string getStrategyName() const override;
    std::pair<int, int> selectTarget(bool visited[10][10]) override;
};

// Medium
class CheckerboardStrategy : public IBotStrategy {
public:
    std::string getStrategyName() const override;
    std::pair<int, int> selectTarget(bool visited[10][10]) override;
};

// Hard
class SmartTargetHuntStrategy : public IBotStrategy {
private:
    std::vector<std::pair<int, int>> priorityTargets;
public:
    std::string getStrategyName() const override;
    std::pair<int, int> selectTarget(bool visited[10][10]) override;
    void onShotResult(int x, int y, ShotResult res) override;
};
