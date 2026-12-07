#include "ShipFactory.h"
#include "FieldManager.h"
#include <iostream>

Ship* RecruitFleetFactory::createShip(ShipType type) const {
    Ship* ship = nullptr;
    switch (type) {
    case ShipType::CRUISER:     ship = new Cruiser(); break;
    case ShipType::TANKER:      ship = new TankerShip(); break;
    case ShipType::SUBMARINE:   ship = new Submarine(); break;
    case ShipType::MOVING_BOAT: ship = new MovingBoat(); break;
    case ShipType::AIR_DRONE:   ship = new AirDrone(); break;
    default:                    ship = new MovingBoat(); break;
    }
    ship->setArmor(0);
    return ship;
}

vector<Ship*> RecruitFleetFactory::createFleet() const {
    vector<Ship*> fleet;
    fleet.push_back(createShip(ShipType::TANKER));
    fleet.push_back(createShip(ShipType::MOVING_BOAT));
    fleet.push_back(createShip(ShipType::SUBMARINE));
    fleet.push_back(createShip(ShipType::AIR_DRONE));
    return fleet;
}

void RecruitFleetFactory::equipFieldDefense(FieldManager& /*field*/) const {
    // рекрутський флот не отримує додаткових захисних мін
}

string RecruitFleetFactory::getDifficultyName() const {
    return "слабкий флот";
}

//стандартний флот

Ship* StandardFleetFactory::createShip(ShipType type) const {
    Ship* ship = nullptr;
    switch (type) {
    case ShipType::CRUISER:
        ship = new Cruiser();
        ship->setArmor(1); // крейсер має 1 одиницю броні
        break;
    case ShipType::TANKER:      ship = new TankerShip(); break;
    case ShipType::SUBMARINE:   ship = new Submarine(); break;
    case ShipType::MOVING_BOAT: ship = new MovingBoat(); break;
    case ShipType::AIR_DRONE:   ship = new AirDrone(); break;
    default:                    ship = new Cruiser(); break;
    }
    return ship;
}

vector<Ship*> StandardFleetFactory::createFleet() const {
    vector<Ship*> fleet;
    fleet.push_back(createShip(ShipType::CRUISER));
    fleet.push_back(createShip(ShipType::TANKER));
    fleet.push_back(createShip(ShipType::MOVING_BOAT));
    fleet.push_back(createShip(ShipType::SUBMARINE));
    fleet.push_back(createShip(ShipType::AIR_DRONE));
    return fleet;
}

void StandardFleetFactory::equipFieldDefense(FieldManager& field) const {
    for (int y = 0; y < 10; y++) {
        for (int x = 0; x < 10; x++) {
            if (field.placeMine(x, y, MapLayer::WATER)) {
                cout << "[StandardFleetFactory]: Встановлено 1 захисну міну.\n";
                return;
            }
        }
    }
}

string StandardFleetFactory::getDifficultyName() const {
    return "Стандартний флот";
}

//посилений флот

Ship* EliteFleetFactory::createShip(ShipType type) const {
    Ship* ship = nullptr;
    switch (type) {
    case ShipType::CRUISER:
        ship = new Cruiser();
        ship->setArmor(2); //подвійна броня
        break;
    case ShipType::TANKER:
        ship = new TankerShip();
        ship->setArmor(2);
        break;
    case ShipType::SUBMARINE:
        ship = new Submarine();
        ship->setArmor(1);
        break;
    case ShipType::MOVING_BOAT:
        // замість слабкого катера елітний флот випускає ще один крейсер
        ship = new Cruiser();
        ship->setArmor(2);
        break;
    case ShipType::AIR_DRONE:
        ship = new AirDrone();
        ship->setArmor(1);
        break;
    default:
        ship = new Cruiser();
        ship->setArmor(2);
        break;
    }
    return ship;
}

vector<Ship*> EliteFleetFactory::createFleet() const {
    vector<Ship*> fleet;
    fleet.push_back(createShip(ShipType::CRUISER));
    fleet.push_back(createShip(ShipType::CRUISER));
    fleet.push_back(createShip(ShipType::TANKER));
    fleet.push_back(createShip(ShipType::SUBMARINE));
    fleet.push_back(createShip(ShipType::AIR_DRONE));
    return fleet;
}

void EliteFleetFactory::equipFieldDefense(FieldManager& field) const {
    int placed = 0;
    for (int y = 0; y < 10 && placed < 3; y++) {
        for (int x = 0; x < 10 && placed < 3; x++) {
            if (field.placeMine(x, y, MapLayer::WATER)) {
                placed++;
            }
        }
    }
    cout << "[EliteFleetFactory]: Встановлено " << placed << " захисні міни прикриття.\n";
}

string EliteFleetFactory::getDifficultyName() const {
    return "Елітний (посилений) флот";
}


Ship* ShipFactory::createShip(ShipType type) {
    StandardFleetFactory factory;
    return factory.createShip(type);
}

vector<Ship*> ShipFactory::createStandardFleet() {
    StandardFleetFactory factory;
    return factory.createFleet();
}