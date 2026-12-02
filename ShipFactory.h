#pragma once
#include <vector>
#include "Ship.h"

using namespace std;

enum class ShipType {
    CRUISER,
    TANKER,
    SUBMARINE,
    MOVING_BOAT,
    AIR_DRONE
};

class ShipFactory {
public:
    static Ship* createShip(ShipType type);
    static vector<Ship*> createStandardFleet();
};