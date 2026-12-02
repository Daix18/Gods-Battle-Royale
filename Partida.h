#pragma once
#include <iostream>
#include <vector>
#include "Library.h"
#include "Dios.h"
using namespace std;

class Partida
{
public:
	Partida();
	Dios* playRound(Dios* player, Dios* opponent);
};

