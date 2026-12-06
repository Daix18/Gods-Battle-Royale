#pragma once
#include <iostream>
#include <vector>
#include "God.h"
using namespace std;

class Game
{
private:

public:
	Game(void);
	God* playRound(God* player, God* opponent);
};