#include "StoreManager.h"

#include <iostream>

StoreManager::StoreManager() {
    catalog["Міна"] = 3;
    catalog["Радар"] = 5;
    catalog["Ремкомплект"] = 6;
    catalog["Авіаудар"] = 8;
}

StoreManager::~StoreManager() {
    for (size_t i = 0; i < undoStack.size(); i++) delete undoStack[i];
    for (size_t i = 0; i < redoStack.size(); i++) delete redoStack[i];
}

void StoreManager::executeCommand(ITransactionCommand* cmd) {
    if (cmd->execute()) {
        undoStack.push_back(cmd);
        for (size_t i = 0; i < redoStack.size(); i++) delete redoStack[i];
        redoStack.clear();
    }
    else {
        delete cmd;
    }
}

void StoreManager::buyItem(PlayerProfile& player, const string& itemName) {
    if (catalog.find(itemName) == catalog.end()) return;
    executeCommand(new BuyItemCommand(player, itemName, catalog[itemName]));
}

void StoreManager::undoLastAction() {
    if (!undoStack.empty()) {
        ITransactionCommand* cmd = undoStack.back();
        undoStack.pop_back();
        cmd->undo();
        redoStack.push_back(cmd);
    }
}

void StoreManager::redoLastAction() {
    if (!redoStack.empty()) {
        ITransactionCommand* cmd = redoStack.back();
        redoStack.pop_back();
        cmd->execute();
        undoStack.push_back(cmd);
    }
}