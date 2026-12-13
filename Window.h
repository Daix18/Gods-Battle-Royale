#pragma once
#include <string>
#include <vector>
using namespace std;

enum GodName { ZEUS, POSEIDON, HADES, ATENEA, ARES, APOLO, ARTEMISA, HEFESTO, HERMES, HERA, NUM_GODS };   //posicion igual al id del juego menos uno

struct CombatState {   //lo que necesita la ventana para dibujar el combate
	int player = ZEUS;   //dios del jugador
	int enemy = ARES;   //dios enemigo
	int playerHealth = 100;
	int playerMaxHealth = 100;
	int enemyHealth = 100;
	int enemyMaxHealth = 100;
};

class Window
{
private:
	int width;
	int height;
	vector<string> screen;   //una fila de texto por cada linea de la pantalla
	CombatState lastState;   //ultimo combate dibujado

	void clear();   //deja la pantalla en blanco
	void show();   //imprime la pantalla en la consola
	void put(int x, int y, const string& text);   //escribe un texto en una posicion
	void putCentered(int y, const string& text);   //escribe un texto centrado en una fila
	void drawBox(int x, int y, int w, int h);   //dibuja un cuadro: ventana, cuadro de texto lo que se necesite
	void drawArt(int centerX, int baseY, const vector<string>& art);   //dibuja un arte en la posicion designada
	void drawHealth(int x, int y, const string& name, int health, int maxHealth);   //dibuja la caja de vida
	void drawCombat(const CombatState& state, const string& text, const vector<string>& options);   //dibuja la escena de combate
	void waitKey();   //espera cualquier tecla
	int readOption(int total);   //pide un numero valido de las opciones
	int chooseWithPreview(const string& title, const string& hint, const vector<string>& names,
		const vector<string>& subtitles, const vector<vector<string>>& arts);   //lista y vista previa: dios y herramientas
public:
	Window();

	void showTitle();   //portada hasta pulsar una tecla

	void showMessage(const string& text);   //mensaje en el centro y espera tecla

	int chooseFromList(const string& title, const string& hint, const vector<string>& options);   //eleccion numerada y devuelve la posicion elegida

	int chooseGod(int total = NUM_GODS);   //muestra los primeros dioses hasta el total de jugadores y devuelve el dios elegido

	int chooseTool(const vector<string>& names, const vector<string>& descriptions);   //lo mismo con las herramientas

	int chooseCombatTool(const vector<string>& names, const vector<string>& descriptions);   //dialogo en el combate para elegir herramienta

	void showCombat(const CombatState& state, const string& text);   //combate con texto y espera una tecla

	int chooseAction(const CombatState& state, const string& text, const vector<string>& options);   //combate con opciones y devuelve la accion elegida
};
