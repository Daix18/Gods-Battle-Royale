#include "InvisiblePassive.h"

string InvisiblePassive::getDescription() const
{
	return "Eres invisible: " + to_string(this->value) + "% de probabilidad de saltar el turno.";
}

bool InvisiblePassive::skipsRound() const
{
	if (rand() % 100 < this->value)
	{
		return true;
	}
	return false;
}