#pragma once
#include <iostream>
#include <string>
using namespace std;

class PassiveEffects
{
private:
	int id;
protected:
	string name;
	int value;
public:
	virtual ~PassiveEffects() = default;
	PassiveEffects(int id, string name, int value) {
		this->id = id;
		this->name = name;
		this->value = value;
	}

	virtual int damageDealt(int damage) const;
	virtual int damageReceived(int damage) const;
	virtual string getDescription() const = 0;
	virtual bool skipsRound() const;
	int getId() const;
};