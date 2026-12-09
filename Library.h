#pragma once
#include <iostream>
#include <string>
#include <vector>

#include "God.h"
#include "Tool.h"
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
};

God* FindGodById(int id, vector<God>& gods);

God* FindGodById(int id, vector<God*>& gods);

void EraseGodOfList(int id, vector<God*>& gods);

Tool* FindToolById(int id, vector<Tool*>& tools);

Tool* FindToolById(int id, vector<Tool>& tools);

bool IsGodInList(God* god, vector<God*>& gods);

void UpdateGodLists(God* winner, God* loser, vector<God*>& restGods, vector<God*>& winnerGods, vector<God*>& loserGods);
