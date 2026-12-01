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

string PlayerProfile::serialize() const {
    string items;
    for (const auto& kv : inventory) {
        if (!items.empty()) items += ",";
        items += kv.first + ":" + to_string(kv.second);
    }
    return name + ";" + to_string(coins) + ";" + to_string(wins) + ";" +
        to_string(losses) + ";" + rank + ";" + items;
}

bool PlayerProfile::deserialize(const string& line, PlayerProfile& out) {
    vector<string> parts;
    stringstream ss(line);
    string token;
    while (getline(ss, token, ';')) parts.push_back(token);
    if (!line.empty() && line.back() == ';') parts.push_back("");
    if (parts.size() < 5 || parts[0].empty()) return false;

    PlayerProfile result(parts[0]);
    try {
        result.coins = stoi(parts[1]);
        result.wins = stoi(parts[2]);
        result.losses = stoi(parts[3]);
    }
    catch (...) {
        return false;
    }
    result.rank = parts[4];

    if (parts.size() >= 6 && !parts[5].empty()) {
        stringstream is(parts[5]);
        string entry;
        while (getline(is, entry, ',')) {
            size_t pos = entry.rfind(':');
            if (pos == string::npos || pos == 0) continue;
            try {
                int qty = stoi(entry.substr(pos + 1));
                if (qty > 0) result.inventory[entry.substr(0, pos)] = qty;
            }
            catch (...) {}
        }
    }
    out = result;
    return true;
}