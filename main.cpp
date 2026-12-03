#include <iostream>
#ifdef _WIN32
#include <windows.h>
#endif

#include "ShipFactory.h"
#include "FieldManager.h"

#include "ICombatObserver.h"
#include "CombatManager.h"
#include "AttackAction.h"

#include "IBotStrategy.h"
#include "BotController.h"
#include "BattleshipGameEngine.h"

#include "RegistrationManager.h"
#include "StoreManager.h"
#include "ITransactionCommand.h"

using namespace std;

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    cout << "\n--- 1. Демонстрація патерна COMMAND (Магазин та керування мінами з Undo/Redo) ---\n";
    RegistrationManager reg;
    PlayerProfile* roma = reg.registerOrLogin("Рома");
    PlayerProfile* botProf = reg.registerOrLogin("ШІ-Флагман");

    StoreManager store;
    store.buyItem(*roma, "Міна");
    store.buyItem(*roma, "Радар");
    store.buyItem(*roma, "Авіаудар");
    roma->displayProfile();

    cout << "-> Скасовуємо покупку Авіаудару (Undo) та перевіряємо баланс:\n";
    store.undoLastAction();
    roma->displayProfile();

    // Strategy
    LinearScanStrategy easyStrat;
    CheckerboardStrategy mediumStrat;
    SmartTargetHuntStrategy hardStrat;
    BotController aiController(&easyStrat);

    BattleshipGameEngine engine(roma, botProf, aiController);

    BattleLoggerObserver battleLogger;
    ScoreBoardObserver scoreBoard;
    engine.getCombat().subscribe(&battleLogger);
    engine.getCombat().subscribe(&scoreBoard);

    cout << "\n--- 2. Демонстрація патерна FACTORY (Створення різнорівневих кораблів) ---\n";
    engine.getField1().placeShip(ShipFactory::createShip(ShipType::CRUISER), 1, 1, true);
    engine.getField1().placeShip(ShipFactory::createShip(ShipType::MOVING_BOAT), 5, 5, true);

    engine.getField2().placeShip(ShipFactory::createShip(ShipType::TANKER), 2, 2, true);
    engine.getField2().placeShip(ShipFactory::createShip(ShipType::SUBMARINE), 0, 0, true);
    engine.getField2().placeShip(ShipFactory::createShip(ShipType::AIR_DRONE), 7, 7, true);

    store.executeCommand(new DeployMineCommand(*roma, engine.getField1(), 0, 0));
    store.undoLastAction();
    store.redoLastAction();

    FieldManager::printSideBySide(engine.getField1(), engine.getField2(), MapLayer::WATER);

    cout << "\n--- 3. Бойова симуляція (Патерни OBSERVER та STRATEGY у дії) ---\n";
    engine.executePlayerShot(9, 9, MapLayer::WATER);       // промах
    engine.executeBotTurn();                              // бот б'є у (0,0) — міна

    aiController.setStrategy(&hardStrat);

    engine.executePlayerShot(2, 2, MapLayer::WATER);       // танкер
    engine.executePlayerShot(3, 2, MapLayer::WATER);
    engine.executePlayerShot(0, 0, MapLayer::UNDERWATER);  // субмарина
    engine.executePlayerShot(1, 0, MapLayer::UNDERWATER);
    engine.executePlayerShot(7, 7, MapLayer::AIR);         // дрон

    FieldManager::printSideBySide(engine.getField1(), engine.getField2(), MapLayer::WATER);

    scoreBoard.printScoreBoard();
    battleLogger.printFullLog();
    battleLogger.printFilteredLog(true);
    roma->displayProfile();

    return 0;
}
