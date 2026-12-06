#include "Game.h"
#include "Library.h"
#include <iostream>
#include <vector>
#include "God.h"
#include "Tool.h"
using namespace std;

Game::Game(void)
{
}

God* Game::playRound(God* player, God* opponent)
{
	int input = -1;
	
	// Introduccion al combate
	// cout << "Jugador: " << player->name << " vs Oponente: " << opponent->name << "\n" << endl;
	cout << "1. Empezar combate" << endl;
	while (input != 1)
	{
		cin >> input;
	}
	system("cls");
	
	// Loop de combate
	while (player->isAlive() && opponent->isAlive())
	{
		cout << "Elige tu accion:" << endl;
		cout << "1. Piedra" << endl;
		cout << "2. Papel" << endl;
		cout << "3. Tijeras" << endl;
		cin >> input;
		if (input < 1 || input > 3)
		{
			cout << "Opcion invalida. Intenta de nuevo." << endl;
		}





	}
}