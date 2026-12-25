
// an object in distributed environment prototype
// 980819, NSH
// models the object as closer as possible to a process

#include "../EVENT/event.h"

#ifndef DOBJ_H
#define DOBJ_H

enum dobjstateT
{
	ready,
	notready,
	wait,
	discarded,
	malfunction,
	other
};

class dobjT
{
	public:
	eventarray *eap;
		// the eventarray to which the object is attached
	dobjT( eventarray *eap_, dobjstateT state_, timetype estimatedproctime_ );
		// constructor
	dobjT();
	dobjstateT state;
		// state of the object
	void enterstate(dobjstateT s);
		// puts the object in the state given as parameter
	timetype estimatedreadytime;
		// estimated time at which the object will become ready
	timetype estimatedproctime;
		// estimated time for a single processing
	dobjstateT delayrequestevent( event *ep);
		// deals with the event for the request in appropriate way
		// according to state
};

dobjT::dobjT()
{
};

dobjT::dobjT
	( eventarray *eap_, dobjstateT state_,
	timetype estimatedproctime_)
{
	eap = eap_;
	enterstate(state_);
	estimatedproctime = estimatedproctime_;
	estimatedreadytime = eap->now();
};

void dobjT::enterstate(dobjstateT s)
{
	state = s;
	if (state==ready)
		estimatedreadytime=eap->now();
};

dobjstateT dobjT::delayrequestevent( event *ep)
{
	if ( 
			(state==notready) ||
			(state==discarded) ||
			(state==malfunction)
		)
		eap->remove(ep);
		// discard the event
		// it's possible that remove() keeps record on removal
	if ( (state==wait) )
	{
		ep->time = 
			( 
				eap->now()>estimatedreadytime?
				eap->now() : estimatedreadytime
			);
		eap->chain(ep->time,ep->data,ep->proc);
		estimatedreadytime+=estimatedproctime;
	};
	return state;
};
		
#endif	
