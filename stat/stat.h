
// stat.h
// a module dealing with statistics and extracts

 
#ifndef STAT_H
#define STAT_H

#include <iostream.h>
#include <stdlib.h>
#include "../MATH/Statistics.h"
#include "../EVENT/event.h"

#define max(x,y) ( (x>y) ? x : y )

class statT
{
	public:
	eventarray *eap;
	double Nmin_for_extract;
	double Nmax_for_extract;
	double Nskip_for_extract;
	double dmax;
	double Nmin_in_dmax;
	long int NEventsHappened0;
	long int NEventsHappenedPerState_MAX;
	statsC e; // extract
	statsC stat; // statistics
	enum statusT {EWAIT=1,EEXTR,ESKIP,ESTOP,EFAIL};
	statusT state; 
	statT *previouscreated;
	static statT *lastcreated;


	statT(void)
	{
		this->previouscreated=this->lastcreated;
		this->lastcreated=this;
	};
	
	int statTFAIL(void)
	{
		return (state==EFAIL);
	};

	int statTSTOP(void)
	{
		return (state==ESTOP);
	};

	int allstatTFAIL(void)
	{
		int result=1;
		for(statT *i=lastcreated; i!=NULL; i=i->previouscreated)
			result=(result && !(i->state==EFAIL) );
		return result;
	};

	int allstatTSTOP(void)
	{
		int result=1;
		for(statT *i=lastcreated; i!=NULL; i=i->previouscreated)
			result=(result && ( (i->state==ESTOP) || (i->state==EFAIL) ) );
		return result;
	};

	void enter(double entry)
	{
		e.enter(entry);
		if ( state == EWAIT )
		{
			if ( e.n >= Nskip_for_extract )
			{
				state = EEXTR;
				initextract();
			};
			if ( ( eap->NEventsHappened - NEventsHappened0 ) > 
					NEventsHappenedPerState_MAX
				)
			{
				state = EFAIL;
			};
		};
		if ( state == ESKIP )
		{
			if ( e.n >= Nskip_for_extract )
			{
				state = EEXTR;
				initextract();
			};
			if ( ( eap->NEventsHappened - NEventsHappened0 ) > 
					NEventsHappenedPerState_MAX
				)
			{
				state = EFAIL;
			};
		};
		if ( state == EEXTR )
		{
			if ( e.n >= Nmin_for_extract )
			{
				state = ESKIP;
				stat.enter(e.sqD());
				initextract();
				if ( stat.d()/stat.av <= dmax )
				{
					state = ESTOP;
				};
			}
			if (e.n >= Nmax_for_extract )
			{
				state = EFAIL;
			};
		};

	};
	void initextract(void)
	{
		e.init();
		if (Nmin_for_extract >= Nmax_for_extract)
		{
			cerr<<"statT::initextract: Nmin_for_extract >= Nmax_for_extract\n";
			cerr<<Nmin_for_extract<<" >= "<< Nmax_for_extract<<"\n";
			exit(25);
		};
		NEventsHappened0 = eap->NEventsHappened;
	};
	void initstatistics
		( 
			eventarray *eap,
			double Nmin_for_extract,
			double Nmax_for_extract,
			double Nskip_for_extract,
			double dmax,
			double Nmin_in_dmax,
			long int NEventsHappenedPerState_MAX
		)
	{
		stat.init();
		e.init();
		state=EWAIT;
		this->eap=eap;
		this->Nmin_for_extract = max(Nmin_for_extract,(Nmin_in_dmax/dmax));
		this->Nskip_for_extract =max(Nskip_for_extract,
			this->Nmin_for_extract/10.0);
		this->Nmax_for_extract = Nmax_for_extract;
		this->dmax = dmax;
		this->Nmin_in_dmax = Nmin_in_dmax;
		this->NEventsHappenedPerState_MAX = NEventsHappenedPerState_MAX;
	};
	void printstat(void)
	{
		cerr<<"state="<<(int)state;
		stat.print("statistics");
	};
		
};

statT *statT::lastcreated = NULL;

#endif
// end stat.h
