#include "God.h"

using namespace std;

void God::receiveDamage(int damagereceived)
{
	int effectiveDefense = (defense * defenseMultiplier) + this->tool.plusDefense;

	int realDamage = damagereceived - effectiveDefense;
	realDamage = this->tool.e->damageReceived(realDamage);

	if (realDamage < 1)
	{
		realDamage = 1;
	}

	health = health - realDamage;

	if (health < 0)
	{
		health = 0;
	}
}

bool God::isAlive() const
{
	if (health > 0)
	{
		return true;
	}
	return false;
}

void God::attack(God& objective)
{
	int effectiveDamage = (damage * attackMultiplier) + this->tool.plusAttack;
	effectiveDamage = this->tool.e->damageDealt(effectiveDamage);
	objective.receiveDamage(effectiveDamage);
}

void God::setTool(const Tool& tool)
{
	this->tool = tool;
}

void God::pickUpTool(const Tool& tool)
{
	if (this->hasTool(tool))
	{
		return;
	}

	for (int i = 0; i < this->tools.size(); i++)
	{
		if (tool.id == this->tools[i].id)
		{
			return;
		}
	}
	this->tools.push_back(tool);
}


void God::swapTool(int numTool)
{
	if (numTool >= 0 && numTool < this->tools.size())
	{
		Tool temporalTool = this->tool;
		this->setTool(tools[numTool]);
		this->tools[numTool] = temporalTool;
	}
}

void God::showInfo() const
{
	cout << "Name: " << this->name << endl;
	cout << "Damage: " << this->damage << endl;
	cout << "Defense: " << this->defense << endl;
	cout << "Health: " << this->health << endl;
	cout << "Current tool: " << this->tool.name << endl;
	cout << "Inventory: " << this->tools.size() << endl;
}

void God::resetStats()
{
	this->health = this->initialhealth;
}

int God::getId()
{
	return this->id;
}

string God::getName()
{
	return this->name;
}

int God::getHealth()
{
	return this->health;
}

bool God::hasTool(const Tool& tool)
{
	if (this->tool.id == tool.id)
	{
		return true;
	}

	for (int i = 0; i < this->tools.size(); i++)
	{
		if (tool.id == this->tools[i].id)
		{
			return true;
		}
	}
	return false;
}

int God::getNumberOfTools()
{
	return this->tools.size() + 1;
}

const Tool& God::getEquippedTool() const
{
	return this->tool;
}

vector<Tool> God::getInventory() const
{
	vector<Tool> inventory;
	inventory.push_back(this->tool);
	for (const Tool& tool : this->tools)
	{
		inventory.push_back(tool);
	}
	return inventory;
}