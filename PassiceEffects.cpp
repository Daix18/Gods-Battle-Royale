#include "PassiveEffects.h"

int PassiveEffects::damageDealt(int damage) const
{
	return damage;
}

int PassiveEffects::damageReceived(int damage) const
{
	return damage;
}

int PassiveEffects::getId() const
{
	return this->id;
}

bool PassiveEffects::skipsRound() const
{
	return false;
}