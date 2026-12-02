#include "ShipFactory.h"

Ship* ShipFactory::createShip(ShipType type) {
    switch (type) {
    case ShipType::CRUISER:     return new Cruiser();
    case ShipType::TANKER:      return new TankerShip();
    case ShipType::SUBMARINE:   return new Submarine();
    case ShipType::MOVING_BOAT: return new MovingBoat();
    case ShipType::AIR_DRONE:   return new AirDrone();
    default:                    return new Cruiser();
    }
}

vector<Ship*> ShipFactory::createStandardFleet() {
    vector<Ship*> fleet;
    fleet.push_back(createShip(ShipType::CRUISER));
    fleet.push_back(createShip(ShipType::TANKER));
    fleet.push_back(createShip(ShipType::MOVING_BOAT));
    fleet.push_back(createShip(ShipType::SUBMARINE));
    fleet.push_back(createShip(ShipType::AIR_DRONE));
    return fleet;
}