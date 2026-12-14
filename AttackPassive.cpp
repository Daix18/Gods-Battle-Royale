#include "AttackPassive.h"

int AttackPassive::damageDealt(int damage) const
{
	int totalDamage = damage + this->value;
	return totalDamage;
}

string AttackPassive::getDescription() const
{
	string value = to_string(this->value);
	return "Tienes +" + value + " de danho en el proximo turno.";
}