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


vector<God> CreateListGods(const vector<GodData>& godsData,	const vector<Tool>& tools, int numPlayers)
{
	vector<God> gods;

	for (const GodData& data : godsData) {
		if (gods.size() >= numPlayers) break;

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

vector<Tool> CreateListTools(const vector<ToolData>& toolsData, const vector<PassiveEffects*> passiveEffectsData)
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

void giveNewTool(Game& game, God* god, vector<Tool> ListOfTools, bool showInterface = false)
{
	if (god->getNumberOfTools() <= ListOfTools.size()) {
		for (const Tool& tool : ListOfTools) {
			if (!god->hasTool(tool)) {
				god->pickUpTool(tool);
				break;   //solo sale cuando ha dado una nueva
			}
		}
		if (showInterface)
		{
			game.window.showMessage("Has obtenido una nueva herramienta en tu inventario!");
		}
	}
}

void SimulateRoundNPC(Game& game, vector<God*>& restGodsNPCs, vector<God*>& restGods, vector<God*>& winnerGods, vector<God*>& loserGods, vector<Tool> ListOfTools) {
	vector<God*> currentRound = restGodsNPCs;

	for (int i = 0; i + 1 < currentRound.size(); i += 2) {
		God* god1 = currentRound[i];
		God* god2 = currentRound[i + 1];

		God* winner = game.simRound(god1, god2);
		God* loser = (winner == god1) ? god2 : god1;

		UpdateGodLists(winner, loser, restGods, winnerGods, loserGods);
		giveNewTool(game, winner, ListOfTools, false);
	}
}

God* SimulateRoundUser(Game& game, God* userGod, vector<God*>& restGods, vector<God*>& winnerGods, vector<God*>& loserGods, vector<Tool> ListOfTools){
	vector<God*> possibleEnemies;

	for (God* god : restGods)
	{
		if (god != userGod)
			possibleEnemies.push_back(god);
	}

	if (possibleEnemies.empty())
		return userGod;

	int randomIndex = rand() % possibleEnemies.size();

	God* enemyGod = possibleEnemies[randomIndex];
	God* winner = game.playRound(userGod, enemyGod);
	God* loser = (winner == userGod) ? enemyGod : userGod;

	UpdateGodLists(winner, loser, restGods,	winnerGods,	loserGods);

	bool showInterface = (winner == userGod);
	giveNewTool(game, winner, ListOfTools, showInterface);
	
	return winner;
}


int main()
{
	srand(time(NULL));

	Game game = Game();

	InvisiblePassive aura(1, "Aura mistica", 20);
	DefensivePassive defensa(2, "Defensa divina", 20);
	AttackPassive ataque(3, "Ataque divino", 30);


	vector<PassiveEffects*> passiveEffectsData = {
		&aura, &defensa,&ataque
	};

	vector<ToolData> toolData = {
		{ 1, "Martillo Divino", 1, 10, 10 },
		{ 2, "Tridente Divino", 2, 20, 0 },
		{ 3, "Espada Divina", 3, 0, 30 }
	};

	vector<GodData> godsData = {
		{ 1, "Zeus",       60, 30, 190, 2, 1, 2, 1 },
		{ 2, "Poseidon",   135, 10, 105, 1, 2, 3, 2 },
		{ 3, "Hades",      40, 30, 170, 3, 1, 2, 3 },
		{ 4, "Atenea",     120, 12, 175, 1, 3, 2, 1 },
		{ 5, "Ares",       45, 25, 275, 3, 1, 1, 2 },
		{ 6, "Apollo",     55, 25, 135, 2, 2, 2, 3 },
		{ 7, "Artemis",    50, 30, 150, 3, 1, 2, 1 },
		{ 8, "Hephaestus", 125, 7, 170, 1, 3, 2, 2 },
		{ 9, "Hermes",     35, 45, 305, 3, 1, 1, 3 },
		{ 10, "Hera",     40, 35, 320, 3, 1, 1, 3 }
	};

	vector<Tool> ListOfTools = CreateListTools(toolData,passiveEffectsData);


	vector<God*> winnerGods;
	vector<God*> loserGods;
	
	int usuarioid = 0;

	// adaptacion a la UI
	game.window.showTitle();

	int numPlayers;
	// adaptacion a la UI
	numPlayers = game.window.chooseFromList("ELIGE CUANTOS JUGADORES VA A HABER", "Escribe el numero de una opcion",
		{ "6 jugadores", "8 jugadores", "10 jugadores" }) + 1;
	if (numPlayers == 1) numPlayers = 6;
	if (numPlayers == 2) numPlayers = 8;
	if (numPlayers == 3) numPlayers = 10;

	vector<God> ListOfGods = CreateListGods(godsData, ListOfTools, numPlayers);

	// adaptacion a la UI
	usuarioid = game.window.chooseGod(numPlayers) + 1;

	God* userGod = FindGodById(usuarioid, ListOfGods);

	//Darle la herramienta
	int toolid;
	// adaptacion a la UI
	vector<string> toolNames;
	vector<string> toolDescriptions;
	for (const Tool& tool : ListOfTools) {
		toolNames.push_back(tool.name);
		toolDescriptions.push_back(tool.e->getDescription());
	}
	toolid = game.window.chooseTool(toolNames, toolDescriptions) + 1;

	Tool* userTool = FindToolById(toolid, ListOfTools);
	while (userTool == nullptr) {
		cout << "Herramienta no válida, elige otra: ";
		cin >> toolid;
		userTool = FindToolById(toolid, ListOfTools);
	}
	userGod->setTool(*userTool);

	vector<God*> allGodsAlive;
	for (God& god : ListOfGods) allGodsAlive.push_back(&god);

	int livesLeft = 2;
	while (allGodsAlive.size() > 1)
	{
		SimulateRoundUser(game, userGod, allGodsAlive, winnerGods, loserGods, ListOfTools);
		if (!IsGodInList(userGod, allGodsAlive))
		{
			game.window.showMessage("GAME OVER");
			break;
		}

		if (IsGodInList(userGod, loserGods))
		{
			livesLeft = 1;
		}
		game.window.showMessage("Sigues en el torneo! Vidas restantes: " + to_string(livesLeft));

		vector<God*> restGodsNPCs;

		for (God* god : allGodsAlive)
		{
			if (god != userGod)
				restGodsNPCs.push_back(god);
		}

		SimulateRoundNPC(game, restGodsNPCs, allGodsAlive, winnerGods, loserGods, ListOfTools);

		if (allGodsAlive.size() == 1 && allGodsAlive[0] == userGod)
		{
			game.window.showMessage("HAS GANADO EL TORNEO!");
			break;
		}
	}
	
}