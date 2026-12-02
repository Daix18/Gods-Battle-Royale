#include "Dios.h"

void Dios::recieveDamage(int damage)
{
	int effectiveDefense = (defense * defenseMultiplier) + this->tool.plusDefense;

	int realDamage = damage - effectiveDefense;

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

bool Dios::isAlive()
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

	objective.recieveDamage(effectiveDamage);
}

void Dios::setTool(const Herramienta& herramienta)
{
	this->tool = herramienta;
}