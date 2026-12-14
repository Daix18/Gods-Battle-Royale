#include "DefensivePassive.h"

int DefensivePassive::damageReceived(int damage) const
{
	int totalDamage = damage - this->value;
	if (totalDamage < 0)
	{
		totalDamage = 0;
	}
	return totalDamage;
}

string DefensivePassive::getDescription() const
{
	string value = to_string(this->value);
	return "Tienes +" + value + " de defensa en el proximo turno.";
}