#pragma once
#include <iostream>
#include <vector>
#include "God.h"
using namespace std;

class Game
{
protected:
	int compareRPS(int choice1, int choice2);
	void resolveRPS(God* player1, God* player2, int resultRPS);
	void showAction(God* player, int action);
	void chooseTool(God* player, bool isPlayer);

public:
	Game(void) {};
	God* playRound(God* player, God* opponent);
	God* simRound(God* god1, God* god2);
};