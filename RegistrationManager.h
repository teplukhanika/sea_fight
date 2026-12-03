#pragma once
#include <string>
#include <vector>
#include "PlayerProfile.h"

class RegistrationManager {
private:
	std::vector<PlayerProfile> registeredPlayers;

public:
	RegistrationManager();

	PlayerProfile* registerOrLogin(const std::string& name);

	void sortAndPrintLeaderboard();

	std::string saveAllToMemoryBuffer() const;

	bool saveToFile(const std::string& path) const;
	bool loadFromFile(const std::string& path);
};