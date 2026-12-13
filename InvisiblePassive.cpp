#include "InvisiblePassive.h"

string InvisiblePassive::getDescription() const
{
	return "Eres invisile, tienes" + to_string(this->value) + "% de probabilidad de saltar la ronda.";
}

bool InvisiblePassive::skipsRound() const
{
	if (rand() % 100 < this->value)
	{
		return true;
	}
	return false;
}