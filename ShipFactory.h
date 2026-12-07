#pragma once
#include <vector>
#include <string>
#include "Ship.h"

using namespace std;

class FieldManager;

enum class ShipType {
    CRUISER,
    TANKER,
    SUBMARINE,
    MOVING_BOAT,
    AIR_DRONE
};

class IFleetFactory {
public:
    virtual ~IFleetFactory() = default;
    virtual Ship* createShip(ShipType type) const = 0;

    virtual vector<Ship*> createFleet() const = 0;

    virtual void equipFieldDefense(FieldManager& field) const = 0;

    virtual string getDifficultyName() const = 0;
};

// слабий флот: 4 базові кораблі, без броні та без мін
class RecruitFleetFactory : public IFleetFactory {
public:
    Ship* createShip(ShipType type) const override;
    vector<Ship*> createFleet() const override;
    void equipFieldDefense(FieldManager& field) const override;
    string getDifficultyName() const override;
};

// стандартний флот: 5 кораблів, легка броня на крейсері + 1 міна
class StandardFleetFactory : public IFleetFactory {
public:
    Ship* createShip(ShipType type) const override;
    vector<Ship*> createFleet() const override;
    void equipFieldDefense(FieldManager& field) const override;
    string getDifficultyName() const override;
};

// посилений флот: 5 кораблів (2 крейсери), броня на всіх + 3 міни
class EliteFleetFactory : public IFleetFactory {
public:
    Ship* createShip(ShipType type) const override;
    vector<Ship*> createFleet() const override;
    void equipFieldDefense(FieldManager& field) const override;
    string getDifficultyName() const override;
};

class ShipFactory {
public:
    static Ship* createShip(ShipType type);
    static vector<Ship*> createStandardFleet();
};