// 980825, NSH
// proc.h
// a base class for processor of requests
// requests a definition of the requests as enum
// see ../queue/queue.h

#ifndef PROC_H
#define PROC_H

#include <stdlib.h>
#include <iostream.h>
#include "../queue/queue.h"
#include "request.h"

class procT
{
	public:
	Queue<requestT> *q; // a queue
	virtual void accept(requestT *r);
	virtual requestT *process(Queueelem<requestT> *r);
	virtual requestT *processfirst(void);
	virtual void onprocessed(requestT *r);
	procT(eventarray *eap_, procT *next_, procT *prev_);
	procT *prev; // previous and next processing device
	procT *next; //
	eventarray *eap; 
};

procT::procT(eventarray *eap_, procT *prev_, procT *next_)
{
	this->eap=eap_;
	q = new Queue<requestT>();
	this->next=next_;
	this->prev=prev_;
};

void procT::accept(requestT *r)
{
	r->taccepted=eap->now();
	r->tproc=0;
	q->pushFIFO(r);
};

requestT *procT::process(Queueelem<requestT> *r)
{
	requestT *result;
	if (r==NULL)
	{
		cerr<<"Error: procT::process(NULL)\n";
		exit(21);
	};
	result=r->seed;
	q->remove(r);
	return result;
};

requestT *procT::processfirst()
{
	return process(q->first);
};

void procT::onprocessed(requestT *r)
{
	this->next->accept(r);
};

#endif
