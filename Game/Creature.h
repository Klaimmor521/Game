#pragma once
class Creature
{
public:
	virtual ~Creature();
	virtual Creature* clone() const = 0;
};