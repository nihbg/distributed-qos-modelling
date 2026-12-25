// 980829, NSH
// process.h
// a base class for processor of requests
// requires a definition of the requests as enum
// see ../queue/queue.h

#ifndef PROCESSD1_H
#define PROCESSD1_H

#include <stdlib.h>
#include <iostream.h>
#include "../queue/queue.h"
#include "../proc/request.h"
#include "../MATH/distr.h"
#include "../MATH/random.h"
#include "../MATH/Statistics.h"




class processT
{
	public:
	class processinterfaceT;
	Queue<requestT> *q; // a queue
	void (accept*) (requestT *r);
	class eprocT;
	eprocT *eproc;
	virtual requestT *process(Queueelem<requestT> *r);
	virtual requestT *processfirst(void);
	virtual void endprocess(void);
	virtual void onprocessed(requestT *r);
	processT(eventarray *eap_, processT *next_, processT *prev_);
	processT *prev; // previous and next processing device
	processT *next; //
	eventarray *eap;
	enum stateT {READY, BUSY};
	stateT state;
};


class processT::eprocT:public eventproc
{
	public:
	processT *superior;
	void onhappen(event *ep)
	{
		superior->endprocess();
	};
	requestT *request;
	eprocT(processT *superior_) 
	{
		superior=superior_;
	};
};

processT::processT(eventarray *eap_, processT *prev_, processT *next_)
{
	this->eap=eap_;
	q = new Queue<requestT>();
	this->next=next_;
	this->prev=prev_;
	state=READY;
	eproc=new eprocT(this);
};


void processT::accept(requestT *r)
{
	// cerr<<this<<"->accept\n";
	r->taccepted=eap->now();
	r->tproc=0;
	q->pushFIFO(r);
	if (state==READY) processfirst();
};



requestT *processT::process(Queueelem<requestT> *qr)
{
	timetype nxttime;
	// static statsC s;
	// cerr<<this<<"->process\n";
	if(state==BUSY)
	{
		cerr<<"Error: processT::process: already BUSY\n";
		exit(22);
	};
	eproc->request=qr->seed;
	q->remove(qr);
	state=BUSY;
	nxttime=eap->now()+expdistr(eproc->request->len,rnd());
	// s.enter(nxttime-eap->now());
	// s.print("Average time for service");
	eap->chain
		(
			nxttime,
			NULL,
			this->eproc
		);
	return NULL; // was missing: GCC 15 emits ud2 for fall-off-end
};

requestT *processT::processfirst()
{
	// cerr<<this<<"->processfirst\n";
	return process(q->first);
};

void processT::endprocess(void)
{
	// cerr<<this<<"->endprocess\n";
	eproc->request->tproc=eap->now();
	onprocessed(eproc->request);
	state=READY;
	if (q->first!=NULL) processfirst();
};

void processT::onprocessed(requestT *r)
{
	// cerr<<this<<"->onprocessed\n";
	if(this->next!=NULL) this->next->accept(r);
	else delete r; // discard the request if processor is not found
};

#endif

