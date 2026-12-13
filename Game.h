#pragma once
#include <iostream>
#include <vector>
#include "God.h"
#include "Window.h"
using namespace std;

class Game
{
protected:
	int compareRPS(int choice1, int choice2);
	void resolveRPS(God* player1, God* player2, int resultRPS);
	string showAction(God* player, int action);   // adaptacion a la UI antes era un void

public:
	Window window;
	Game(void) {};
	God* playRound(God* player, God* opponent);
	God* simRound(God* god1, God* god2);
};