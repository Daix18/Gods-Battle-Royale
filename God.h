#pragma once
#include <iostream>
#include "Tool.h"
#include <vector>

using namespace std;

class God
{
	private:
		int id;
		int health;
		int initialhealth;
		int damage;
		int defense;
		float attackMultiplier;
		float defenseMultiplier;
		float healthMultiplier;
	protected:
		string name;
		Tool tool;
		vector<Tool> tools;
	public:

		God(string name,int id,int damage, int defense, int health,
			float attackMultiplier, float defenseMultiplier,
			float healthMultiplier,Tool tool) : tool(tool) {
			this->name = name;
			this->id = id;
			this->damage = damage;
			this->defense = defense;
			this->health = health * healthMultiplier;
			this->initialhealth = this->health;
			this->attackMultiplier = attackMultiplier;
			this->defenseMultiplier = defenseMultiplier;
			this->healthMultiplier = healthMultiplier;
	}
		void receiveDamage(int damagereceived);
		bool isAlive() const;
		void attack(God& objective);
		void setTool(const Tool& tool);
		void pickUpTool(const Tool& tool);
		void swapTool(int numTool);
		void showInfo() const;
		void resetStats();
		int getId();
		string getName();
		int getHealth();
		bool hasTool(const Tool& tool);
		int getNumberOfTools();
		const Tool& getEquippedTool() const;
		vector<Tool> getInventory() const;
};