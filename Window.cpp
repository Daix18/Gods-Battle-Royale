#include <iostream>
#include <cstdlib>
#include <conio.h>
#include "Window.h"
#include "GodArt.h"
#include "ToolArt.h"

const string GOD_NAMES[NUM_GODS] = {   // nombres en el orden de los ids del juego
	"ZEUS", "POSEIDON", "HADES", "ATENEA", "ARES",
	"APOLO", "ARTEMISA", "HEFESTO", "HERMES", "HERA"
};
const string GOD_TITLES[NUM_GODS] = {   //sutitulos
	"Dios del rayo", "Dios del mar", "Dios del inframundo",
	"Diosa de la sabiduria", "Dios de la guerra",
	"Dios del sol y la musica", "Diosa de la caza", "Dios de la forja",
	"Dios mensajero", "Reina de los dioses"
};

Window::Window() //detalles de la ventana de la consola
{
	width = 120;   //columnas
	height = 40;   //filas
	system("mode con cols=120 lines=44");   //filas extra para el imput
	clear();
}

// ------------------------------------------------------------------------------- dibujo

void Window::clear()
{
	screen.assign(height, string(width, ' ')); //limpiar ventana
}

void Window::show() //imprime la ventana en la consola por filas a lo impresora
{
	system("cls"); //limpia la consola
	for (int y = 0; y < height; y++)
	{
		cout << screen[y] << endl;   //e imprime una fila
	}
}

void Window::put(int x, int y, const string& text) //escribe un texto en la pantalla en la posicion designada
{
	for (int i = 0; i < (int)text.size(); i++)
	{
		if (x + i >= 0 && x + i < width && y >= 0 && y < height)
		{
			screen[y][x + i] = text[i];
		}
	}
}

void Window::putCentered(int y, const string& text) //centra un texto como el logo o la seleccion de personajes
{
	put((width - (int)text.size()) / 2, y, text); //la columna que deja el texto en el centro
}

void Window::drawBox(int x, int y, int w, int h) //dibuja los marcos de la ventana y cuadro de dialogo
{
	for (int j = 1; j < h - 1; j++)
	{
		put(x, y + j, "|" + string(w - 2, ' ') + "|"); // filas del medio dejando el interior vacio
	}
	put(x, y, "+" + string(w - 2, '-') + "+"); //fila de la tapa de arriba
	put(x, y + h - 1, "+" + string(w - 2, '-') + "+"); //fila de la tapa de abajo
}

void Window::drawArt(int centerX, int baseY, const vector<string>& art)
{
	int artWidth = 0;   // ancho de la fila mas larga
	for (int i = 0; i < (int)art.size(); i++)
	{
		if ((int)art[i].size() > artWidth)
			artWidth = (int)art[i].size();
	}

	int startX = centerX - artWidth / 2;   //columna donde queda centrado
	int startY = baseY - (int)art.size() + 1;   //fila de abajo para poner en la base

	for (int i = 0; i < (int)art.size(); i++)
	{
		for (int j = 0; j < (int)art[i].size(); j++)
		{
			if (art[i][j] != ' ')   //los expacios son trasparentes y no se dibujan
				put(startX + j, startY + i, string(1, art[i][j]));
		}
	}
}

void Window::drawHealth(int x, int y, const string& name, int health, int maxHealth)
{
	if (health < 0)
		health = 0;   //la vida no baja de cero

	int filled = 0;   //casillas llenas de la barra
	if (maxHealth > 0)
		filled = health * 16 / maxHealth;
	if (health > 0 && filled == 0)
		filled = 1;   //con algo de vida se ve al menos una casilla
	if (filled > 16)
		filled = 16;   //nunca mas de las que caben

	drawBox(x, y, 36, 5);   
	put(x + 2, y + 1, name);   //nombre del dios al lado de la barra
	put(x + 2, y + 3, "HP [" + string(filled, '#') + string(16 - filled, '.') + "] "
		+ to_string(health) + "/" + to_string(maxHealth));
}

void Window::drawCombat(const CombatState& state, const string& text, const vector<string>& options)
{
	lastState = state;   //se guarda para el dialogo de herramientas
	clear();

	drawArt(96, 20, ART_FRONT[state.enemy]);   //enemigo arriba a la derecha
	put(78, 21, string(36, '_'));   //su plataforma
	drawArt(24, 28, ART_BACK[state.player]);   //jugador abajo a la izquierda
	put(6, 29, string(36, '_'));

	drawHealth(40, 8, GOD_NAMES[state.enemy], state.enemyHealth, state.enemyMaxHealth);   //vidas de cada uno
	drawHealth(44, 22, GOD_NAMES[state.player], state.playerHealth, state.playerMaxHealth);

	drawBox(0, 31, 120, 9);   //recuadro de abajo donde sale el texto y las opciones

	if (options.empty())
	{
		put(3, 33, text.substr(0, 110));   //sin opciones se usa todo el ancho
		return;
	}

	put(3, 33, text.substr(0, 64));   //con opciones el cuadro se parte
	for (int y = 32; y < 39; y++)
	{
		put(70, y, "|");   //linea separadora
	}
	for (int i = 0; i < (int)options.size() && i < 6; i++)
	{
		string line = to_string(i + 1) + ". " + options[i];   //opcion con su numero
		put(73 + (i % 2) * 23, 33 + (i / 2) * 2, line.substr(0, 22));
	}
}

// ----------------------------------------------------- intro

void Window::waitKey()
{
	_getch();
}

int Window::readOption(int total)
{
	int option = 0;

	while (true)
	{
		cout << "Elige una opcion (1-" << total << "): ";
		cin >> option;

		if (cin.fail())   //cualquier cosa que no sea lo que no se tiene que poner
		{
			cin.clear();
			cin.ignore(1000, '\n');
		}
		else if (option >= 1 && option <= total)   //numero en el rango
		{
			return option - 1;
		}
	}
}

// ---------------------------------------------------------- pantallas

void Window::showTitle()
{
	clear();
	drawBox(0, 0, 120, 40);   //ejemplo de dibujar marco de toda la pantalla

	putCentered(10, "   _____  ____  _____   _____ ");
	putCentered(11, "  / ____|/ __ \\|  __ \\ / ____|");
	putCentered(12, " | |  __| |  | | |  | | (___  ");
	putCentered(13, " | | |_ | |  | | |  | |\\___ \\ ");
	putCentered(14, " | |__| | |__| | |__| |____) |");
	putCentered(15, "  \\_____|\\____/|_____/|_____/ ");
	putCentered(19, "B A T T L E   R O Y A L E");
	putCentered(32, "Pulsa cualquier tecla para empezar");

	show();
	waitKey();
}

void Window::showMessage(const string& text)
{
	clear();
	drawBox(0, 0, 120, 40);
	putCentered(18, text);   //y mensaje en el centro
	putCentered(32, "Pulsa cualquier tecla para continuar");
	show();
	waitKey();
}

int Window::chooseFromList(const string& title, const string& hint, const vector<string>& options) //para elegir num jugadores
{
	int total = (int)options.size();
	if (total == 0)
		return -1;

	clear();
	drawBox(0, 0, 120, 40);
	putCentered(4, title);

	for (int i = 0; i < total; i++)
	{
		put(40, 9 + i * 2, to_string(i + 1) + ". " + options[i]);
	}

	putCentered(34, hint);
	show();
	return readOption(total);   //imput del jugador
}

int Window::chooseWithPreview(const string& title, const string& hint, const vector<string>& names, //para elegir dios y tool
	const vector<string>& subtitles, const vector<vector<string>>& arts)
{
	vector<string> lines;   //lineas de la lista
	for (int i = 0; i < (int)names.size(); i++)
	{
		string line = names[i];
		if (!subtitles[i].empty())
			line += " - " + subtitles[i];
		lines.push_back(line);
	}

	while (true)   //se repite hasta que se confirma una opcion
	{
		int choice = chooseFromList(title, hint, lines);   //pantalla de la lista de elecciones

		clear();   //pantalla de vista previa de la eleccion
		drawBox(0, 0, 120, 40);
		drawArt(60, 30, arts[choice]);   //dibujo en el centro
		put(40, 31, string(40, '_'));   //plataforma para personajes
		putCentered(33, "< " + names[choice] + " >");
		putCentered(34, subtitles[choice]);
		putCentered(37, "1. Elegir     2. Volver a la lista");
		show();

		if (readOption(2) == 0)
			return choice;
	}
}

int Window::chooseGod(int total)
{
	if (total < 1 || total > NUM_GODS)
		total = NUM_GODS;   //sin un numero valido salen todos

	vector<string> names;   //nombres de los dioses
	vector<string> titles;   //subtitulos
	vector<vector<string>> arts;   //dibujos

	for (int i = 0; i < total; i++)   //para que no de error hay tantas elecciones como jugadores
	{
		names.push_back(GOD_NAMES[i]);
		titles.push_back(GOD_TITLES[i]);
		arts.push_back(ART_FRONT[i]);   //en la presentacion van los sprites de frente, loa que luego usamos pa el enemigo
	}

	return chooseWithPreview("ELIGE A TU DIOS", "Escribe el numero de un dios para verlo", names, titles, arts);
}

int Window::chooseTool(const vector<string>& names, const vector<string>& descriptions)
{
	if (names.empty() || names.size() > 3)
		return -1;

	vector<vector<string>> arts;

	for (int i = 0; i < (int)names.size(); i++)
	{
		arts.push_back(TOOL_ART[i]);   //en orden igual que en el juego
	}

	return chooseWithPreview("ELIGE TU HERRAMIENTA", "Escribe el numero de una herramienta para verla", names, descriptions, arts);
}

int Window::chooseCombatTool(const vector<string>& names, const vector<string>& descriptions)
{
	if (names.empty())
		return -1;

	int total = (int)names.size();
	if (total > 3)
		total = 3;   //las que caben en el cuadro

	drawCombat(lastState, "Elige una herramienta para usar este turno:", {});

	for (int i = 0; i < total; i++)
	{
		string line = to_string(i + 1) + ". " + names[i] + " - " + descriptions[i];   //subtitulo con la pasiva
		put(3, 35 + i, line.substr(0, 114));
	}

	show();
	return readOption(total);
}

void Window::showCombat(const CombatState& state, const string& text)
{
	drawCombat(state, text, {});   //combate sin opciones
	put(116, 37, "v");
	show();
	waitKey();
}

int Window::chooseAction(const CombatState& state, const string& text, const vector<string>& options)
{
	if (options.empty())
		return -1;

	int total = (int)options.size();
	if (total > 6)
		total = 6;

	drawCombat(state, text, options);   //combate ya con opciones numeradas
	show();
	return readOption(total);   //devuelve la posicion elegida
}
