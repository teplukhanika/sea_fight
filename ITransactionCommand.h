#pragma once
#include <string>
#include "PlayerProfile.h"

class FieldManager;

class ITransactionCommand {
public:
    virtual ~ITransactionCommand() {}
    virtual bool execute() = 0;
    virtual void undo() = 0;
    virtual std::string getDescription() const = 0;
};

class BuyItemCommand : public ITransactionCommand {
private:
    PlayerProfile& player;
    std::string itemName;
    int price;
    bool executed;
public:
    BuyItemCommand(PlayerProfile& p, const std::string& item, int cost);
    bool execute() override;
    void undo() override;
    std::string getDescription() const override;
};

class DeployMineCommand : public ITransactionCommand {
private:
    PlayerProfile& player;
    FieldManager& field;
    int x, y;
    bool executed;
public:
    DeployMineCommand(PlayerProfile& p, FieldManager& f, int posX, int posY);
    bool execute() override;
    void undo() override;
    std::string getDescription() const override;
};