#ifndef IState_h
#define IState_h

#include "Actor.h"

class IState
{
public:
	virtual ~IState() = 0;
	virtual IState* update(Actor& actor) = 0;
};

#endif