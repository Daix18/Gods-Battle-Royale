#pragma once
#include <iostream>
#include "Herramienta.h"
using namespace std;

struct GodData {
	string name;
	int id;
	int attack;
	int defense;
	int health;
	int attackMultiplier;
	int defenseMultiplier;
	int healthMultiplier;
	Herramienta tool;
};

struct ToolData {
	int id;
	string name;
	PassiveEffects e;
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
