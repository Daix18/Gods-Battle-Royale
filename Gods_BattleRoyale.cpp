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

void giveNewTool(God* god, vector<Tool> ListOfTools)
{
	if (god->getNumberOfTools() <= ListOfTools.size()) {
		for (const Tool& tool : ListOfTools) {
			if (!god->hasTool(tool))
				god->pickUpTool(tool);
			break;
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
		giveNewTool(winner, ListOfTools);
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
	giveNewTool(winner, ListOfTools);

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
		{ 8, "Hephaestus", 55, 100, 110, 1, 3, 2, 2 },
		{ 9, "Hermes",     75, 50, 90,  3, 1, 1, 3 },
		{ 10, "Hera",     75, 50, 90,  3, 1, 1, 3 }
	};

	vector<Tool> ListOfTools = CreateListTools(toolData,passiveEffectsData);


	vector<God*> winnerGods;
	vector<God*> loserGods;
	
	int usuarioid = 0;

	cout << "Hola" << endl;

	int numPlayers;
	cout << "Elige cuantos jugadores va a haber: 1) 6 jugadores 2) 8 jugadores 3) 10 jugadores" << endl;
	cin >> numPlayers;
	while (numPlayers != 1 && numPlayers != 2 && numPlayers != 3)
	{
		cout << "Elige un numero del 1 al 3: ";
		cin >> numPlayers;
	}
	if (numPlayers == 1) numPlayers = 6;
	if (numPlayers == 2) numPlayers = 8;
	if (numPlayers == 3) numPlayers = 10;

	vector<God> ListOfGods = CreateListGods(godsData, ListOfTools, numPlayers);

	cout << "Elige tu personaje (1-" << numPlayers << "): ";
	cin >> usuarioid;
	while (usuarioid > numPlayers || usuarioid < 1) {
		cout << "Elige un numero del 1 al " << numPlayers << ": ";
		cin >> usuarioid;
	}

	God* userGod = FindGodById(usuarioid, ListOfGods);

	cout << "Has elegido:" + userGod->getName() << endl;

	//Darle la herramienta
	int toolid;
	cout << "Elige una herramienta para empezar el juego:" << endl;
	cin >> toolid;

	Tool* userTool = FindToolById(toolid, ListOfTools);
	while (userTool == nullptr) {
		cout << "Herramienta no válida, elige otra: ";
		cin >> toolid;
		userTool = FindToolById(toolid, ListOfTools);
	}
	userGod->setTool(*userTool);

	vector<God*> allGodsAlive;
	for (God& god : ListOfGods) allGodsAlive.push_back(&god);

	while (allGodsAlive.size() > 1)
	{
		SimulateRoundUser(game, userGod, allGodsAlive, winnerGods, loserGods, ListOfTools);

		if (!IsGodInList(userGod, allGodsAlive))
		{
			cout << "GAME OVER" << endl;
			break;
		}

		vector<God*> restGodsNPCs;

		for (God* god : allGodsAlive)
		{
			if (god != userGod)
				restGodsNPCs.push_back(god);
		}

		SimulateRoundNPC(game, restGodsNPCs, allGodsAlive, winnerGods, loserGods, ListOfTools);

		if (allGodsAlive.size() == 1 && allGodsAlive[0] == userGod)
		{
			cout << "¡HAS GANADO EL TORNEO!" << endl;
			break;
		}
	}
	
}