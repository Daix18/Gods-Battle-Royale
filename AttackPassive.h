#pragma once
#include "PassiveEffects.h"
class AttackPassive : public PassiveEffects
{
public:
	AttackPassive(int id, string name, int value) : PassiveEffects(id,name, value) {}

	int damageDealt(int damage) const override;

	string getDescription() const override;
};

