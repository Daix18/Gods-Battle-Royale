#pragma once
#include <iostream>
#include "Tool.h"
#include <vector>

using namespace std;

class God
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
		Tool tool;
		vector<Tool> tools;

		God(string name,int id,int damage, int defense, int health, 
			float attackMultiplier, float defenseMultiplier, 
			float healthMultiplier,Tool tool) : tool(tool) {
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
		void attack(God& objective);
		void setTool(const Tool& tool);
		void pickUpTool(const Tool& tool);
		void swapTool(int numTool);
		void showInfo() const;
};