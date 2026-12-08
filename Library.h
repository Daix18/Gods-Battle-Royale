#pragma once
#include <iostream>
#include <string>
#include "God.h"
using namespace std;

struct GodData {
	int id;
	string name;
	int attack;
	int defense;
	int health;
	float attackMultiplier;
	float defenseMultiplier;
	float healthMultiplier;
	int toolId;
};

struct ToolData {
	int id;
	string name;
	int passiveId;
	int plusDefense;
	int plusAttack;
<<<<<<< Updated upstream
};
=======
};

enum PassiveType {
	Defense,
	Attack,
	Invisible,
};

struct PassiveEffects {
	int id;
	string name;
	PassiveType type;
	int value;
};

God* FindGodById(int id, vector<God>& gods);

God* FindGodById(int id, vector<God*>& gods);

void EraseGodOfList(int id, vector<God*>& gods);

Tool* FindToolById(int id, vector<Tool*>& tools);

Tool* FindToolById(int id, vector<Tool>& tools);
>>>>>>> Stashed changes
