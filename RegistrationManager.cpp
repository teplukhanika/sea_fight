#include "RegistrationManager.h"
#include <iostream>
#include <algorithm>
#include <sstream>
#include <fstream>

using namespace std;

RegistrationManager::RegistrationManager() { registeredPlayers.reserve(100); }

PlayerProfile* RegistrationManager::registerOrLogin(const string& name) {
    for (size_t i = 0; i < registeredPlayers.size(); i++)
        if (registeredPlayers[i].getName() == name) return &registeredPlayers[i];
    registeredPlayers.push_back(PlayerProfile(name));
    cout << "[Реєстрація]: Створено новий профіль '" << name << "' (25 монет).\n";
    return &registeredPlayers.back();
}

void RegistrationManager::sortAndPrintLeaderboard() {
    sort(registeredPlayers.begin(), registeredPlayers.end(), [](const PlayerProfile& a, const PlayerProfile& b) {
        if (a.getWins() != b.getWins()) return a.getWins() > b.getWins();
        return a.getBalance() > b.getBalance();
        });
    cout << "\n--- ТАБЛИЦЯ ЛІДЕРІВ (Відсортовано за перемогами) ---\n";
    for (size_t i = 0; i < registeredPlayers.size(); i++) {
        cout << i + 1 << ".";
        registeredPlayers[i].displayProfile();
    }
}

string RegistrationManager::saveAllToMemoryBuffer() const {
    stringstream ss;
    for (size_t i = 0; i < registeredPlayers.size(); i++) {
        ss << registeredPlayers[i].serialize() << "\n";
    }
    return ss.str();
}

bool RegistrationManager::saveToFile(const string& path) const {
    ofstream out(path);
    if (!out) {
        cout << "[Збереження]: Не вдалося відкрити файл '" << path << "' для запису.\n";
        return false;
    }
    out << saveAllToMemoryBuffer();
    if (!out) return false;
    cout << "[Збереження]: Збережено профілів: " << registeredPlayers.size() << " -> " << path << "\n";
    return true;
}

bool RegistrationManager::loadFromFile(const string& path) {
    ifstream in(path);
    if (!in) {
        cout << "[Завантаження]: Файл '" << path << "' не знайдено.\n";
        return false;
    }
    vector<PlayerProfile> loaded;
    string line;
    int bad = 0;
    while (getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        PlayerProfile p;
        if (PlayerProfile::deserialize(line, p)) loaded.push_back(p);
        else bad++;
    }
    registeredPlayers = loaded;
    registeredPlayers.reserve(100);
    cout << "[Завантаження]: Відновлено профілів: " << registeredPlayers.size();
    if (bad > 0) cout << " (пропущено пошкоджених рядків: " << bad << ")";
    cout << "\n";
    return true;
}
