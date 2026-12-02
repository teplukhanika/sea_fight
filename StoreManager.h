#pragma once

#include <string>
#include <map>
#include <vector>
#include "ShopItem.h"
#include "PlayerProfile.h"
#include "ITransactionCommand.h"

using namespace std;

class StoreManager {
private:
    map<string, int> catalog;
    vector<ITransactionCommand*> undoStack;
    vector<ITransactionCommand*> redoStack;

public:
    StoreManager();
    ~StoreManager();
    
    void executeCommand(ITransactionCommand* cmd);
    void buyItem(PlayerProfile& player, const string& itemName);
    void undoLastAction();
    void redoLastAction();
};