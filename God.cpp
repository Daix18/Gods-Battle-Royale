#include "God.h"

void God::recieveDamage(int damage)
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

bool God::isAlive()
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

	objective.recieveDamage(effectiveDamage);
}

void God::setTool(const Tool& herramienta)
{
	this->tool = herramienta;
}