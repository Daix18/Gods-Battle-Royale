#pragma once
#include "Library.h"
#include "PassiveEffects.h"

class Tool
{
public:
	int id;
	string name;
	const PassiveEffects *e;
	int plusDefense;
	int plusAttack;
	Tool(int id, string name, const PassiveEffects *e, int plusDefense, int plusAttack){
		this->id = id;
		this->name = name;
		this->e = e;
		this->plusDefense = plusDefense;
		this->plusAttack = plusAttack;
	}
	
<<<<<<< Updated upstream
	void addPassive(PassiveEffects *e);
=======
	void addPassive(PassiveEffects e);
	int getId();
};
>>>>>>> Stashed changes

};