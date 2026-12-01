#pragma once
#include <string>
#include <map>


using namespace std;

class FieldManager;

class PlayerProfile {
private:
    string name;
    string rank;
    int coins;
    int wins;
    int losses;
    map<string, int> inventory;


public:
    PlayerProfile(const string& playerName = "Гість");

    string getName() const;
    int getBalance() const;
    int getWins() const;

    void recordWin();
    void recordLoss();

    bool spendCoins(int amount);
    void refundCoins(int amount);

    void addItem(const std::string& item, int qty = 1);
    bool removeItem(const std::string& item, int qty = 1);

    void displayProfile() const;

    std::string serialize() const;
    static bool deserialize(const std::string& line, PlayerProfile& out);
};