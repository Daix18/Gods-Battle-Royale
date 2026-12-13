#include "Game.h"
#include "Library.h"
#include <iostream>
#include <vector>
#include "God.h"
#include "Tool.h"
using namespace std;

const int DRAW_DMG = 10;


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


int Game::compareRPS(int choice1, int choice2)
{
	if (choice1 == choice2)
	{
		return 0; // Empate
	}
	if ((choice1 == 1 && choice2 == 3) || (choice1 == 2 && choice2 == 1) || (choice1 == 3 && choice2 == 2))
	{
		return 1; // Ganador: choice 1
	}
	return -1; // Ganador: choice 2
}


// adaptacion a la UI
// void Game::showAction(God* player, int action)
// case 1: cout << player->getName() << " ha elegido Piedra" << endl; break;
// case 2: cout << player->getName() << " ha elegido Papel" << endl; break;
// case 3: cout << player->getName() << " ha elegido Tijeras" << endl; break;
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


// Ejecuta una ronda entre jugador y NPC con interfaz
God* Game::playRound(God* player, God* opponent)
{
	int playerInput = -1;
	int enemyAction;

	//Datos necesarios para la interfaz de combate:
	CombatState state;
	state.player = player->getId() - 1;
	state.enemy = opponent->getId() - 1;
	state.playerHealth = player->getHealth();
	state.playerMaxHealth = player->getMaxHealth();
	state.enemyHealth = opponent->getHealth();
	state.enemyMaxHealth = opponent->getMaxHealth();

	// adaptacion a la UI
	// // PARA ENRIQUE
	// // AQUI SE INTRODUCE EL COMBATE ENTRE LOS DOS PERSONAJES
	// // PUEDES QUITAR EL PRIMER COUT PARA PONER TU INTERFAZ
	// // PERO QUIZA ES MEJOR PRINTEAR DESDE UNA FUNCION APARTE PARA MANTENER ESTA PARTE LEGIBLE
	// cout << "Jugador: " << player->getName() << " vs Oponente: " << opponent->getName() << "\n" << endl;
	// cout << "1. Empezar combate" << endl;
	// while (playerInput != 1)
	// {
	// 	cin >> playerInput;
	// }
	// system("cls");
	window.showCombat(state, "Jugador: " + player->getName() + " vs Oponente: " + opponent->getName());

	// Loop de combate
	while (player->isAlive() && opponent->isAlive())
	{
		// Obtenemos acciones de jugador y enemigo
		
		// adaptacion a la UI
		// cout << "Elige tu accion:" << endl;
		// cout << "1. Piedra" << endl;
		// cout << "2. Papel" << endl;
		// cout << "3. Tijeras" << endl;
		// cin >> playerInput;
		// if (playerInput < 1 || playerInput > 3)
		// {
		// 	cout << "Opcion invalida. Intenta de nuevo." << endl;
		// }
		playerInput = window.chooseAction(state, "Elige tu accion:", { "Piedra", "Papel", "Tijeras" }) + 1;
		enemyAction = rand() % 3 + 1;

		// adaptacion a la UI
		// system("cls");
		// // PARA ENRIQUE
		// // DENTRO DE showAction SE PRINTEA LO QUE HACE CADA PERSONAJE
		// // LO HAGO EN UNA FUNCION APARTE PARA QUE EL CODIGO AQUI SEA MAS LEGIBLE
		// // PUEDES CAMBIAR LA FUNCION POR DENTRO PARA QUE TE CUADRE CON LA INTERFAZ
		// showAction(player, playerInput);
		// showAction(opponent, enemyAction);
		string text = showAction(player, playerInput) + ". " + showAction(opponent, enemyAction);

		resolveRPS(player, opponent, compareRPS(playerInput, enemyAction));

		// adaptacion a la UI
		// // PARA ENRIQUE
		// // ESTOS PRINTS LOS PUEDES QUITAR SI TIENES ALGUNA INTERFAZ PARA LA VIDA
		// cout << "Vida restante: " << endl;
		// cout << player->getName() << ": " << player->getHealth() << endl;
		// cout << opponent->getName() << ": " << opponent->getHealth() << "\n" << endl;
		//
		// playerInput = -1;
		// cout << "1. Jugar siguiente turno" << endl;
		// while (playerInput != 1) {
		// 	cin >> playerInput;
		// }
		// system("cls");

		// Vida restante en las barras de la ventana
		state.playerHealth = player->getHealth();
		state.enemyHealth = opponent->getHealth();
		window.showCombat(state, text);
	}

	// Fin del combate
	
	// adaptacion a la UI:
	// cout << "Combate finalizado! El ganador es: " << endl;
	if (opponent->isAlive())
	{
		// adaptacion a la UI:
		// cout << opponent->getName() << endl;
		window.showCombat(state, "Combate finalizado! El ganador es: " + opponent->getName());
		return opponent;
	}
	// adaptacion a la UI:
	// cout << player->getName() << endl;
	window.showCombat(state, "Combate finalizado! El ganador es: " + player->getName());
	return player;
}


// Simula la ronda entre dos NPCs sin interfaz
God* Game::simRound(God* god1, God* god2)
{
	int action1, action2;

	while (god1->isAlive() && god2->isAlive())
	{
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