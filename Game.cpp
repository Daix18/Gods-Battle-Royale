#include "Game.h"
#include "Library.h"
#include <iostream>
#include <vector>
#include "God.h"
#include "Tool.h"
using namespace std;

const int DRAW_DMG = 70;

int Game::compareRPS(int player1Choice, int player2Choice)
{
	if (player1Choice == player2Choice)
	{
		return 0; // Empate
	}
	if ((player1Choice == 1 && player2Choice == 3) || (player1Choice == 2 && player2Choice == 1) || (player1Choice == 3 && player2Choice == 2))
	{
		return 1; // Ganador: player 1
	}
	return -1; // Ganador: player 2
}


void Game::resolveRPS(God* player1, God* player2, int resultRPS)
{	
	if (resultRPS == 1)
	{	
		player1->attack(*player2);
	}
	else if (resultRPS == -1)
	{
		player2->attack(*player1);
	}
	else
	{
		player1->receiveDamage(DRAW_DMG);
		player2->receiveDamage(DRAW_DMG);
	}
}


string Game::showAction(God* player, int action)
{
	switch (action)
	{
	case 1:
		return player->getName() + " ha elegido Piedra";
	case 2:
		return player->getName() + " ha elegido Papel";
	case 3:
		return player->getName() + " ha elegido Tijeras";
	}
	return "";
}


void Game::chooseTool(God* god, bool isPlayer)
{
	int toolChoice = -1;
	int numTools = god->getNumberOfTools();
	vector<Tool> inventory = god->getInventory();

	if (numTools > 1)
	{
		if (isPlayer) // Mostrar interfaz si el que elige es el jugador
		{
			// adaptacion a la UI antes se listaban con cout y se leia con cin
			vector<string> names;
			vector<string> descriptions;
			for (const Tool& tool : inventory)
			{
				names.push_back(tool.name);
				descriptions.push_back(tool.e->getDescription());
			}
			toolChoice = window.chooseCombatTool(names, descriptions) + 1;
		}
		else // Eleccion random si es NPC
		{
			toolChoice = rand() % numTools + 1;
		}

		if (toolChoice != 1) // toolChoice = 1 es la herramienta actual, no se hace nada
		{ 
			god->swapTool(toolChoice - 2);
		}
	}
}


God* Game::playRound(God* player, God* opponent)
{
	int playerInput = -1;
	int enemyAction;
	int enemyToolId;
	
	// Resetear vida al maximo antes de empezar el combate
	player->resetStats();
	opponent->resetStats();

	//adaptacion a la UI
	CombatState state;
	state.player = player->getId() - 1;
	state.enemy = opponent->getId() - 1;
	state.playerHealth = player->getHealth();
	state.enemyHealth = opponent->getHealth();
	state.playerMaxHealth = player->getHealth();
	state.enemyMaxHealth = opponent->getHealth();
	window.showCombat(state, "Combate entre " + player->getName() + " (Jugador) y " + opponent->getName());

	// Loop de combate
	while (player->isAlive() && opponent->isAlive())
	{	
		// Eleccion de herramienta
		chooseTool(player, true);
		chooseTool(opponent, false);

		//adaptacion a la UI
		string tools = player->getName() + ": " + player->getEquippedTool().name + "    " + opponent->getName() + ": " + opponent->getEquippedTool().name;

		// Obtenemos acciones de jugador y enemigo
		//adaptacion a la UI
		playerInput = window.chooseAction(state, tools + ". | Elige tu accion:", { "Piedra", "Papel", "Tijeras" }) + 1;
		enemyAction = rand() % 3 + 1;
		
		//adaptacion a la UI
		string text = showAction(player, playerInput) + ". " + showAction(opponent, enemyAction);
		if (!player->getEquippedTool().e->skipsRound() && !opponent->getEquippedTool().e->skipsRound())
		{
			resolveRPS(player, opponent, compareRPS(playerInput, enemyAction));
		}
		else
		{
			text += ". Se ha saltado el turno. Nadie recibe danho";
		}

		//adaptacion a la UI: la vida se ve en las barras
		state.playerHealth = player->getHealth();
		state.enemyHealth = opponent->getHealth();
		window.showCombat(state, text);
	}

	// Fin del combate
	//adaptacion a la UI
	if (opponent->isAlive())
	{
		window.showCombat(state, "Combate finalizado! El ganador es: " + opponent->getName());
		return opponent;
	}
	window.showCombat(state, "Combate finalizado! El ganador es: " + player->getName());
	return player;
}


God* Game::simRound(God* god1, God* god2)
{
	int action1, action2;
	god1->resetStats();
	god2->resetStats();

	while (god1->isAlive() && god2->isAlive())
	{
		chooseTool(god1, false);
		chooseTool(god2, false);
		action1 = rand() % 3 + 1;
		action2 = rand() % 3 + 1;
		if (!god1->getEquippedTool().e->skipsRound() && !god2->getEquippedTool().e->skipsRound())
		{
			resolveRPS(god1, god2, compareRPS(action1, action2));
		}
	}
	
	if (god1->isAlive())
	{
		return god1;
	}
	return god2;
}