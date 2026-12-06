#pragma once
#include <iostream>
#include "Herramienta.h"
#include <vector>

using namespace std;

class Dios
{
	private:
		int id;
	public:
		string name;
		int damage;
		int defense;
		int health;
		float attackMultiplier;
		float defenseMultiplier;
		float healthMultiplier;
		Herramienta tool;
		vector<Herramienta> tools;

		Dios(string name,int id,int damage, int defense, int health, 
			float attackMultiplier, float defenseMultiplier, 
			float healthMultiplier,Herramienta tool) : tool(tool) {
			this->name = name;
			this->id = id;
			this->damage = damage;
			this->defense = defense;
			this->health = health;
			this->attackMultiplier = attackMultiplier;
			this->defenseMultiplier = defenseMultiplier;
			this->healthMultiplier = healthMultiplier;
	}
		void recieveDamage(int damagereceived);
		bool isAlive();
		void attack(Dios& objective);
		void setTool(const Herramienta& tool);
		void pickUpTool(const Herramienta& tool);
		void swapTool(int numTool);
		void showInfo() const;
};