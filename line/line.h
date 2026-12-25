// 980829, NSH
// line.h
// a base class for processor of requests
// requires a definition of the requests as enum
// see ../queue/queue.h

#ifndef LINE_H
#define LINE_H

#include <stdlib.h>
#include <iostream.h>
#include "../queue/queue.h"
#include "../proc/request.h"
#include "../MATH/distr.h"
#include "../MATH/random.h"
#include "../MATH/Statistics.h"

template <class NextType, class PrevType> class lineT
{
	public:
	Queue<requestT> *q; // a queue
	class eprocT;
	eprocT *eproc;
	virtual void accept(requestT *r);
	virtual requestT *process(Queueelem<requestT> *r);
	virtual requestT *processfirst(void);
	virtual void endprocess(void);
	virtual void onprocessed(requestT *r);
	lineT(eventarray *eap_, NextType *next_, PrevType *prev_);
	PrevType *prev; // previous and next processing device
	NextType *next; //
	eventarray *eap;
	enum stateT {READY, BUSY};
	stateT state;
};

class lineT::eprocT:public eventproc
{
	public:
	lineT *superior;
	void onhappen(event *ep)
	{
		superior->endprocess();
	};
	requestT *request;
	eprocT(lineT *superior_) 
	{
		superior=superior_;
	};
};

template <class NextType, class PrevType> lineT::lineT
	(eventarray *eap_, PrevType *prev_, NextType *next_)
{
	this->eap=eap_;
	q = new Queue<requestT>();
	this->next=next_;
	this->prev=prev_;
	state=READY;
	eproc=new eprocT(this);
};


template <class NextType, class PrevType> void lineT::accept(requestT *r)
{
	// cerr<<this<<"->accept\n";
	r->taccepted=eap->now();
	r->tproc=0;
	q->pushFIFO(r);
	if (state==READY) processfirst();
};



template <class NextType, class PrevType> requestT *lineT::process(Queueelem<requestT> *qr)
{
	timetype nxttime;
	// static statsC s;
	// cerr<<this<<"->process\n";
	if(state==BUSY)
	{
		cerr<<"Error: lineT::process: already BUSY\n";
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
};

template <class NextType, class PrevType> requestT *lineT::processfirst()
{
	// cerr<<this<<"->processfirst\n";
	return process(q->first);
};

template <class NextType, class PrevType> void lineT::endprocess(void)
{
	// cerr<<this<<"->endprocess\n";
	eproc->request->tproc=eap->now();
	onprocessed(eproc->request);
	state=READY;
	if (q->first!=NULL) processfirst();
};

template <class NextType, class PrevType> void lineT::onprocessed(requestT *r)
{
	// cerr<<this<<"->onprocessed\n";
	if(this->next!=NULL) this->next->accept(r);
	else delete r; // discard the request if processor is not found
};

#endif

