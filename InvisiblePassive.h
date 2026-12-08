#pragma once
#include "PassiveEffects.h"
class InvisiblePassive : public PassiveEffects
{
public:
	InvisiblePassive(int id, string name, int value) : PassiveEffects(id, name, value) {}

	string getDescription() const override;

	bool skipsRound() const override;
};