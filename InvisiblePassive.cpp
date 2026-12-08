#include "InvisiblePassive.h"

string InvisiblePassive::getDescription() const
{
	return "Eres invisile, te saltas la ronda.";
}

bool InvisiblePassive::skipsRound() const
{
	return true;
}