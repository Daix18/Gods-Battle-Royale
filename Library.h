#pragma once
#include <iostream>
#include <string>
using namespace std;

struct GodData {
	string name;
	int id;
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
