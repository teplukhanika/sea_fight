#include "ITransactionCommand.h"
#include "FieldManager.h"
#include <iostream>

using namespace std;

BuyItemCommand::BuyItemCommand(PlayerProfile& p, const string& item, int cost)
    : player(p), itemName(item), price(cost), executed(false) {
}

bool BuyItemCommand::execute() {
    if (player.spendCoins(price)) {
        player.addItem(itemName, 1);
        executed = true;
        cout << "[Command Execute]: " << player.getName() << " купив '" << itemName
            << "' за " << price << " монет.\n";
        return true;
    }
    return false;
}

void BuyItemCommand::undo() {
    if (executed) {
        player.removeItem(itemName, 1);
        player.refundCoins(price);
        executed = false;
        cout << "[Command Undo]: Повернено '" << itemName << "' у магазин! +"
            << price << " монет гравцю " << player.getName() << ".\n";
    }
}

string BuyItemCommand::getDescription() const { return "Купівля " + itemName; }

DeployMineCommand::DeployMineCommand(PlayerProfile& p, FieldManager& f, int posX, int posY)
    : player(p), field(f), x(posX), y(posY), executed(false) {
}

bool DeployMineCommand::execute() {
    if (player.removeItem("Міна", 1) && field.placeMine(x, y, MapLayer::WATER)) {
        executed = true;
        cout << "[Command Execute]: " << player.getName() << " встановив міну у ("
            << x << "," << y << ").\n";
        return true;
    }
    return false;
}

void DeployMineCommand::undo() {
    if (executed) {
        field.removeMine(x, y, MapLayer::WATER);
        player.addItem("Міна", 1);
        executed = false;
        cout << "[Command Undo]: Міну у (" << x << "," << y
            << ") демонтовано і повернено в інвентар!\n";
    }
}

string DeployMineCommand::getDescription() const { return "Встановлення міни"; }