#pragma once
#include <iostream>
#include <vector>
#include "Library.h"
#include "God.h"
using namespace std;

class Game
{
public:
	Game(void);
	God* playRound(God* player, God* opponent);
};