#include <iostream>
#include <vector>
#include "Game.h"
#include "God.h"
#include "Tool.h"
#include "Library.h"
using namespace std;

vector<God> CreateListGods(int len, vector<GodData> godsData){
	vector <God> gods;

	for (int i = 0; i < len; i++) {
		GodData data = godsData[i];

		gods.emplace_back(
			data.name,
			data.id,
			data.attack,
			data.defense,
			data.health,
			data.attackMultiplier,
			data.defenseMultiplier,
			data.healthMultiplier,
			data.tool
		);
	}

	return gods;
}

int main()
{
	//int lenListGods = 6;

	//vector<PassiveEffects> passiveEffectsData = {
	//	{ 1, "Aura mistica", PassiveType::Invisible, 40 },
	//	{ 2, "Defensa divina", PassiveType::Defense, 20 },
	//	{ 3, "Ataque divino", PassiveType::Attack, 30 }
	//};

	//vector<ToolData> toolData = {
	//	{ 1, "Hammer", 1, 10, 20 },
	//	{ 2, "Trident", 2, 20, 10 },
	//	{ 3, "Sword", 3, 0, 30 }
	//};

	//vector<GodData> godsData = {
	//	{ "Zeus", 1, 80, 40, 100, 2, 1, 2, 1 },
	//	{ "Poseidon", 2, 60, 70, 120, 1, 2, 3, 2 },
	//	{ "Hades", 3, 90, 50, 90, 3, 1, 2, 3 }
	//};

	PassiveEffects passive1(1, "Rabia", Attack, 10);
	PassiveEffects passive2(2, "Duro como la piedra", Defense, 50);
	Tool tool1("Lanza",passive1, 0, 10);
	Tool tool2("Piedra", passive2, 15, 0);
	God dios1("Malphite", 0, 20, 50, 120, 1.2, 2.0, 1.2, tool2);
	God dios2("Darius", 1, 50, 20, 100, 1.4, 1.1, 1.2, tool1);
	cout << dios2.health << endl;
	dios1.attack(dios2);
	cout << dios2.health << endl;
	while (dios2.isAlive())
	{
		dios1.attack(dios2);
		cout << dios2.health << endl;
	}
}