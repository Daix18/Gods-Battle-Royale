#pragma once
#include "PassiveEffects.h"
class DefensivePassive : public PassiveEffects
{
public:
	DefensivePassive(int id, string name, int value) : PassiveEffects(id, name, value) {}

	int damageReceived(int damage) const override;

	string getDescription() const override;
};