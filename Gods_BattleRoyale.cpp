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


vector<God> CreateListGods(const vector<GodData>& godsData,	const vector<Tool>& tools)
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


<<<<<<< Updated upstream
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
=======
vector<Tool> CreateListTools(const vector<ToolData>& toolsData, const vector<PassiveEffects>& passiveEffectsData)
>>>>>>> Stashed changes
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

void SimulateRounds(Game& game, vector<God*> restGods, vector<God*> winnerGods, vector<God*> loserGods) {
	for (int i = 0; i + 1 < restGods.size(); i += 2) {
		God* god1 = restGods[i];
		God* god2 = restGods[i+1];

		God* winner = game.simRound(god1, god2);
		God* loser = (winner == god1) ? god2 : god1;

		winnerGods.push_back(winner);

		//Comprobar si el perdedor ya estaba en la lista
		bool found = false;

		for (God* god : loserGods) {
			if (god->getId() == loser->getId()) {
				found = true;
				break;
			}
		}

		if (found) {
			EraseGodOfList(loser->getId(), loserGods);
			EraseGodOfList(loser->getId(), restGods);
		}
			
		else
			loserGods.push_back(loser);
	}
}


int main()
{
	srand(time(NULL));

	Game game = Game();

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
		{ 1, "Zeus",       80, 40, 100, 2, 1, 2, 1 },
		{ 2, "Poseidon",   60, 70, 120, 1, 2, 3, 2 },
		{ 3, "Hades",      90, 50, 90,  3, 1, 2, 3 },
		{ 4, "Athena",     65, 90, 100, 1, 3, 2, 1 },
		{ 5, "Ares",       100, 40, 90, 3, 1, 1, 2 },
		{ 6, "Apollo",     85, 55, 95,  2, 2, 2, 3 },
		{ 7, "Artemis",    90, 45, 100, 3, 1, 2, 1 },
		{ 8, "Hephaestus",55, 100, 110,1, 3, 2, 2 },
		{ 9, "Hermes",     75, 50, 90,  3, 1, 1, 3 },
		{ 10, "Hera",     75, 50, 90,  3, 1, 1, 3 }
	};

	vector<Tool> ListOfTools = CreateListTools(toolData,passiveEffectsData);

	vector<God> ListOfGods = CreateListGods(godsData, ListOfTools);

	vector<God*> winnerGods;
	vector<God*> loserGods;
	
	int usuarioid;

	cout << "Hola" << endl;
	cout << "Elige tu personaje:" << endl;
	cin >> usuarioid;

	God* userGod = FindGodById(usuarioid, ListOfGods);

	cout << "Has elegido:" + userGod->getName() << endl;

	//Darle la herramienta
	int toolid;
	cout << "Elige una herramienta para empezar el juego:" << endl;
	cin >> toolid;

	Tool* userTool = FindToolById(toolid, ListOfTools);

	userGod->setTool(*userTool);

	//Creo un vector con el resto de gods
	vector<God*> restGods;
	for (God& god : ListOfGods) {
		if (god.getId() != userGod->getId()) {
			restGods.push_back(&god);
		}
	}

	//Elegir el enemigo de la primera partida
	int randomIndex = rand() % ListOfGods.size();
	God* enemyGod = restGods[randomIndex];

	//Elimino el enemyGod de la lista
	EraseGodOfList(randomIndex, restGods);

	//Partida 1
	God* winnerGod = game.playRound(userGod, enemyGod);

	if (winnerGod == enemyGod)
		winnerGods.push_back(enemyGod);
	else
		winnerGods.push_back(userGod);

	//Partida intermedia de los NPCs
	SimulateRounds(game, restGods, winnerGods, loserGods);


	
}