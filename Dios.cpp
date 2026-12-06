#include "Dios.h"

using namespace std;

void Dios::receiveDamage(int damagereceived)
{
	int effectiveDefense = (defense * defenseMultiplier) + this->tool.plusDefense;

	int realDamage = damagereceived - effectiveDefense;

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

bool Dios::isAlive() const
{
	if (health > 0)
	{
		return true;
	}
	return false;
}

void Dios::attack(Dios& objective)
{
	int effectiveDamage = (damage * attackMultiplier) + this->tool.plusAttack;

	objective.receiveDamage(effectiveDamage);
}

void Dios::setTool(const Herramienta& tool)
{
	this->tool = tool;
}

void Dios::pickUpTool(const Herramienta& tool)
{
	this->tools.push_back(tool);
}

void Dios::swapTool(int numTool)
{

	if (numTool >= 0 && numTool < this->tools.size())
	{
		Herramienta temporalTool = this->tool;
		this->setTool(tools[numTool]);
		this->tools[numTool] = temporalTool;
	}
}

void Dios::showInfo() const
{
	cout << "Name: " << this->name << endl;
	cout << "Damage: " << this->damage << endl;
	cout << "Defense: " << this->defense << endl;
	cout << "Health: " << this->health << endl;
	cout << "Current tool: " << this->tool.name << endl;
	cout << "Inventory: " << this->tools.size() << endl;
}