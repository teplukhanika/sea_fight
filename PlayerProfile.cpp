#include "PlayerProfile.h"
#include "FieldManager.h"
#include <iostream>
#include <iomanip>
#include <sstream>

using namespace std;

PlayerProfile::PlayerProfile(const string& playerName)
    : name(playerName), rank("Курсант"), coins(25), wins(0), losses(0) {
}

string PlayerProfile::getName() const { return name; }
int PlayerProfile::getBalance() const { return coins; }
int PlayerProfile::getWins() const { return wins; }



void PlayerProfile::recordWin() { 
    wins++; 
    coins += 10; 
    rank = (wins >= 2) ? "Капітан" : "Лейтенант";
}

void PlayerProfile::recordLoss() { losses++; coins += 2; }

bool PlayerProfile::spendCoins(int amount) {
    if (amount < 0) return false;
    if (coins >= amount) {
        coins -= amount;
        return true;
    }
    return false;
}

void PlayerProfile::refundCoins(int amount) { coins += amount; }

void PlayerProfile::addItem(const string& item, int qty) { inventory[item] += qty; }

bool PlayerProfile::removeItem(const string& item, int qty) {
    if (inventory[item] >= qty) {
        inventory[item] -= qty;
        if (inventory[item] == 0) inventory.erase(item);
        return true;
    }
    return false;
}

void PlayerProfile::displayProfile() const {
    cout << "\n|^^^^ ПРОФІЛЬ: " << name << " [" << rank << "] | Монет: " << coins
        << " | Перемог: " << wins << " ^^^^|\n";
    if (inventory.empty()) cout << "  Інвентар порожній\n";
    for (const auto& kv : inventory) cout << "  - " << kv.first << ": " << kv.second << " шт.\n";
}