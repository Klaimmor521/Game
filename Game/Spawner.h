#pragma once
#include "Creature.h"
class Spawner
{
public:
	Spawner(Creature* prototype) : prototype(prototype) {};
	Creature* spawnCreature()
	{
		return prototype->clone();
	}
private:
	Creature* prototype;
};