// 980826, NSH
// process.h
// a base class for processor of requests
// requires a definition of the requests as enum
// see ../queue/queue.h

#ifndef PROCESS_H
#define PROCESS_H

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
	char *name;
	Queue<requestT> *q; // a queue
	class eprocT;
	eprocT *eproc;
	virtual void accept(requestT *r);
	virtual requestT *process(Queueelem<requestT> *r);
	virtual requestT *processfirst(void);
	virtual void endprocess(void);
	virtual void onprocessed(requestT *r);
	virtual void setnext(processT *next);
	virtual void setcalc(processT *next_);
	processT(eventarray *eap_, char *name, processT *next_, processT *prev_);
	processT *prev; // previous and next processing device
	processT *next; //
	processT *calc; // a processing which gathers statistics on the requests
						// after current processing
	processT *previouscreated;
	static processT *lastcreated;
	eventarray *eap;
	timetype tbusy; // the busy time since the creation fo the object
	long int procrequests; // requests processed since 
								 //the creation of the object
	enum stateT {READY, BUSY};
	stateT state;
	processT();
	void printbusy(void);
	void printallbusy(void);
};

processT * processT::lastcreated=NULL;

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

processT::processT(
	eventarray *eap_, char *name, 
	processT *prev_, processT *next_)
{
	this->eap=eap_;
	q = new Queue<requestT>();
	this->next=next_;
	this->prev=prev_;
	state=READY;
	eproc=new eprocT(this);
	calc=NULL;
	this->name=name;
	tbusy=0.0;
	procrequests=0;
	previouscreated=lastcreated;
	lastcreated=this;
};

void processT::setnext(processT *next_)
{
	this->next=next_;
};

void processT::setcalc(processT *calc_)
{
	this->calc=calc_;
};

void processT::accept(requestT *r)
{
	// cerr<<this<<"->accept\n";
	r->taccepted=eap->now();
	r->tproc=0;
	q->pushFIFO(r);
	if (q->n_elements>MAX_LEN_OF_QUEUE-3)
	{
		cerr<<"warning: q->n_elements>MAX_LEN_OF_QUEUE-3 in process"<<name<<"\n";
		exit(24);
	};	
	if (state==READY) processfirst();
};



requestT *processT::process(Queueelem<requestT> *qr)
{
	timetype nxttime;
	requestT *r1;
	// static statsC s;
	// cerr<<this<<"->process\n";
	if(state==BUSY)
	{
		cerr<<"Error: processT::process: already BUSY\n";
		exit(22);
	};
	eproc->request=qr->seed;
	r1=q->remove(qr);
	state=BUSY;
	r1->trproc=eap->now();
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
	// cerr<<name<<"->onprocessed\n";
	tbusy+=(r->tproc-r->trproc);
	procrequests++;
	if(this->calc!=NULL) {cerr<<"*";this->calc->accept(r);};
	if(this->next!=NULL) this->next->accept(r);
	else delete r; // discard the request if a processor is not found
};

void processT::printbusy(void)
{
	cerr<<name<<"::printbusy()="<<this->tbusy/eap->now()<<"\n";
};

void processT::printallbusy(void)
{
	for(processT * i=lastcreated; i!=NULL; i=i->previouscreated) 
		i->printbusy();
};

#endif

