#include <iostream>
#include <vector>
#include <string>
#include "Game.h"
#include "God.h"
#include "Tool.h"
#include "Library.h"
#include "InvisiblePassive.h"
#include "AttackPassive.h"
#include "DefensivePassive.h"
using namespace std;


vector<God> CreateListGods(
	const vector<GodData>& godsData,
	const vector<Tool>& tools)
{
	vector<God> gods;

	for (const GodData& data : godsData) {

		for (const Tool& tool : tools) {

			if (data.toolId == tool.id) {
				gods.emplace_back(
					data.name,
					data.id,
					data.attack,
					data.defense,
					data.health,
					data.attackMultiplier,
					data.defenseMultiplier,
					data.healthMultiplier,
					tool
				);

				break;
			}
		}
	}

	return gods;
}


God* ChooseUserGod(int id, vector<God>& gods) {
	for (God& god : gods) {
		if (god.getId() == id) {
			return &god;
		}
	}
	return nullptr;
}


vector<Tool> CreateListTools(
	const vector<ToolData>& toolsData,
	const vector<PassiveEffects*> passiveEffectsData)
{
	vector<Tool> tools;

	for (const ToolData& data : toolsData) {

		for (const PassiveEffects* passive : passiveEffectsData) {

			if (data.passiveId == passive->getId()) {

				tools.emplace_back(
					data.id,
					data.name,
					passive,
					data.plusDefense,
					data.plusAttack
				);

				break;
			}
		}
	}

	return tools;
}


int main()
{
	Game game = Game();
	int lenListGods = 6;

	InvisiblePassive aura(1, "Aura mistica", 40);
	DefensivePassive defensa(2, "Defensa divina", 20);
	AttackPassive ataque(3, "Ataque divino", 30);


	vector<PassiveEffects*> passiveEffectsData = {
		&aura, &defensa,&ataque
	};

	vector<ToolData> toolData = {
		{ 1, "Hammer", 1, 10, 20 },
		{ 2, "Trident", 2, 20, 10 },
		{ 3, "Sword", 3, 0, 30 }
	};

	vector<GodData> godsData = {
		{ "Zeus", 1, 80, 40, 100, 2, 1, 2, 1 },
		{ "Poseidon", 2, 60, 70, 120, 1, 2, 3, 2 },
		{ "Hades", 3, 90, 50, 90, 3, 1, 2, 3 }
	};

	vector<Tool> tools = CreateListTools(
		toolData,
		passiveEffectsData
	);

	vector<God> ListOfGods = CreateListGods(
		godsData,
		tools
	);
	int usuarioid;

	cout << "Hola" << endl;
	cout << "Elige tu personaje:" << endl;
	cin >> usuarioid;

	God* userGod = ChooseUserGod(usuarioid, ListOfGods);

	cout << "Has elegido:" + userGod->getName() << endl;



	//PassiveEffects passive1("Rabia", Attack, 10);
	//PassiveEffects passive2("Duro como la piedra", Defense, 50);
	//Tool tool1("Lanza",passive1, 0, 10);
	//Tool tool2("Piedra", passive2, 15, 0);
	//God dios1("Malphite", 0, 20, 50, 120, 1.2, 2.0, 1.2, tool2);
	//God dios2("Darius", 1, 50, 20, 100, 1.4, 1.1, 1.2, tool1);
	God dios2("Darius", 4, 50, 20, 100, 1.4, 1.1, 1.2, tools[0]);
	//cout << dios2.health << endl;
	cout << "Luchas contra: " + dios2.getName() << endl;
	cout << "Vida Enemigo: " + dios2.getHealth() << endl;
	game.playRound(userGod, &dios2);
	while (dios2.isAlive())
	{
		cout << "Has atacado al enemigo" << endl;
		userGod->attack(dios2);
		cout << "Vida Enemigo: " + dios2.getHealth() << endl;
	}
}