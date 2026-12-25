
// NSH, 980826
// reqgen.h
// a header file used as a prototype for request generators

// needs reqtypeT to be defined before inlcusion request.h
// see request.h for details

#ifndef REQGEN_H
#define REQGEN_H

#include <math.h>
#include <stdlib.h>
#include "../EVENT/event.h"
#include "../MATH/random.h"
#include "../MATH/distr.h"
#include "../proc/request.h"
#include "../process/process.h"
#include "../MATH/Statistics.h"

class requestgeneratorT:public processT
{
	public:
	// eventarray *eap;
	virtual void generaterequest(reqtypeT rt);
	virtual void setnextrequesttime(void);
	reqtypeT type;
	class propT
	{	public:
		double lambda; // frequency of issuing requests
		double N; // length of the request
	};
	propT prop;
	class eprocT;
	eprocT *eproc;
	requestgeneratorT
		(eventarray *eap_, char *name, reqtypeT type_, 
		processT *reqproc_, double lambda_, double N_);
	void setlambda(double lambda);
	void setN(double N);
};

void requestgeneratorT::setlambda(double lambda)
{
	this->prop.lambda=lambda;
};

void requestgeneratorT::setN(double N)
{
	this->prop.N=N;
};

class requestgeneratorT::eprocT:public eventproc
{
	public:
	requestgeneratorT *superior;
	void onhappen(event *ep)
	{
		superior->generaterequest(superior->type);
			// passes a request to processor
		superior->setnextrequesttime();	// the loop
	};
	eprocT(requestgeneratorT *superior_)
	{
		superior=superior_;
	};
};
	
requestgeneratorT::requestgeneratorT
	(
		eventarray *eap_,
		char *name,
		reqtypeT type_,
		processT *reqproc_, 
		double lambda_, 
		double N_
	):processT(eap_,name,NULL,reqproc_)
{
	eap=eap_;
	type=type_;
	prop.lambda=lambda_;
	prop.N=N_;
	eproc = new eprocT(this);
	setnextrequesttime();
};

void requestgeneratorT::generaterequest(reqtypeT rt)
{
	requestT *r;
	r = new requestT(this->eap,cexpdistr(1/prop.N,rnd(),10*prop.N),rt);
		// exponential distribution of the lengths
	// cerr << "len=" << r->len << "\n";
	// if (r->len<0) throw r->len;
	next->accept(r);
};


void requestgeneratorT::setnextrequesttime(void)
{
	timetype nxttime;
	// static statsC s;
	nxttime=eap->now()+cexpdistr(prop.lambda,rnd(),10/prop.lambda);
	// s.enter(nxttime-eap->now());
	// s.print("Average time b/n requests");
	eap->chain(nxttime,NULL,this->eproc);
};

#endif
