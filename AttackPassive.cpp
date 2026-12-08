#include "AttackPassive.h"

int AttackPassive::damageDealt(int damage) const
{
	int totalDamage = damage + this->value;
	return totalDamage;
}

string AttackPassive::getDescription() const
{
	string value = to_string(this->value);
	return "Aumenta tu ataque en " + value;
}