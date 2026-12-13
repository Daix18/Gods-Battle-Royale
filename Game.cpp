#include "Game.h"
#include "Library.h"
#include <iostream>
#include <vector>
#include "God.h"
#include "Tool.h"
using namespace std;

const int DRAW_DMG = 50;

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


void Game::showAction(God* player, int action)
{
	switch (action)
	{
	case 1:
		cout << player->getName() << " ha elegido Piedra" << endl;
		break;
	case 2:
		cout << player->getName() << " ha elegido Papel" << endl;
		break;
	case 3:
		cout << player->getName() << " ha elegido Tijeras" << endl;
		break;
	}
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
			cout << "Elige una herramienta para usar este turno:" << endl;
			for (int i = 0; i < numTools; ++i)
			{
				cout << i + 1 << ". " << inventory[i].name << endl;
			}
			while (toolChoice < 1 || toolChoice > numTools)
			{
				cin >> toolChoice;
			}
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
	
	// PARA ENRIQUE
	// AQUI SE INTRODUCE EL COMBATE ENTRE LOS DOS PERSONAJES
	// PUEDES QUITAR EL PRIMER COUT PARA PONER TU INTERFAZ
	// PERO QUIZA ES MEJOR PRINTEAR DESDE UNA FUNCION APARTE PARA MANTENER ESTA PARTE LEGIBLE
	system("cls");
	cout << "Combate entre " << player->getName() << "(Jugador) y " << opponent->getName() << "\n" << endl;
	cout << "1. Empezar combate" << endl;
	while (playerInput != 1)
	{
		cin >> playerInput;
	}
	system("cls");
	
	// Loop de combate
	while (player->isAlive() && opponent->isAlive())
	{	
		// Eleccion de herramienta
		chooseTool(player, true);
		chooseTool(opponent, false);

		cout << "Herrameinta jugador: " << player->getEquippedTool().name << endl;
		cout << "Herrameinta oponente: " << opponent->getEquippedTool().name << endl;

		// Obtenemos acciones de jugador y enemigo
		cout << "Elige tu accion:" << endl;
		cout << "1. Piedra" << endl;
		cout << "2. Papel" << endl;
		cout << "3. Tijeras" << endl;
		cin >> playerInput;
		if (playerInput < 1 || playerInput > 3)
		{
			cout << "Opcion invalida. Intenta de nuevo." << endl;
		}
		enemyAction = rand() % 3 + 1;
		
		// PARA ENRIQUE
		// DENTRO DE showAction SE PRINTEA LO QUE HACE CADA PERSONAJE
		// LO HAGO EN UNA FUNCION APARTE PARA QUE EL CODIGO AQUI SEA MAS LEGIBLE
		// PUEDES CAMBIAR LA FUNCION POR DENTRO PARA QUE TE CUADRE CON LA INTERFAZ
		system("cls");
		showAction(player, playerInput);
		showAction(opponent, enemyAction);
		if (!player->getEquippedTool().e->skipsRound() && !opponent->getEquippedTool().e->skipsRound())
		{
			resolveRPS(player, opponent, compareRPS(playerInput, enemyAction));
		}
		else
		{
			cout << "Se ha saltado el turno. Nadie recibe danho" << endl;
		}

		// PARA ENRIQUE
		// ESTOS PRINTS LOS PUEDES QUITAR SI TIENES ALGUNA INTERFAZ PARA LA VIDA
		cout << "Vida restante: " << endl;
		cout << player->getName() << ": " << player->getHealth() << endl;
		cout << opponent->getName() << ": " << opponent->getHealth() << "\n" << endl;

		playerInput = -1;
		cout << "1. Jugar siguiente turno" << endl;
		while (playerInput != 1) {
			cin >> playerInput;
		}
		system("cls");
	}

	// Fin del combate
	cout << "Combate finalizado! El ganador es: " << endl;
	if (opponent->isAlive())
	{
		cout << opponent->getName() << endl;
		return opponent;
	}
	cout << player->getName() << endl;
	return player;
}


God* Game::simRound(God* god1, God* god2)
{
	int action1, action2;

	while (god1->isAlive() && god2->isAlive())
	{
		chooseTool(god1, false);
		chooseTool(god2, false);
		action1 = rand() % 3 + 1;
		action2 = rand() % 3 + 1;
		resolveRPS(god1, god2, compareRPS(action1, action2));
	}
	
	if (god1->isAlive())
	{
		return god1;
	}
	return god2;
}