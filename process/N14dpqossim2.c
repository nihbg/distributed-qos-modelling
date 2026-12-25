// 980830, NSH
// dpqossim.c
// a simulation of distributed processing

// with extraction of low-level (functional) parameters of QoS


// request types should be included before 'request.h'
enum reqtypeT {CHAT1,CHAT2,type1,type2,LOCALLOAD};

#include <iostream.h>
#include <stdlib.h>
#include <math.h>

#include "../EVENT/event.h"
#include "../MATH/random.h"
#include "../MATH/distr.h"
#include "../MATH/Student.h"
#include "../MATH/Statistics.h"
#include "../queue/queue.h"
#include "../process/process.h"
#include "../proc/request.h"
#include "../reqgen/reqgen.h"
#include "../stat/stat.h"

#define CALCULATE 0

class COMMLINE:public processT
{
	public:
	double length; // length in meters
	double signalspeed; // speed of the signal in m/s
	timetype delaypererror; // delay per error in seconds
	double errorsperbit; // BER
								// shouldn't be very low in order to be simulated
	double throughput; // bits per second
	double protocoldelay; // delay determined by the protocols
	requestT *process(Queueelem<requestT> *qr)
	{
		timetype nxttime;
		requestT *r1;
	  	// cout<<this<<"->process\n";
	  	if(state==BUSY)
	  	{
	     	cout<<"Error: processT::process: already BUSY\n";
	     	exit(22);
	  	};
	  	eproc->request=qr->seed;
	  	r1=q->remove(qr);
	  	r1->trproc=eap->now();
 	  	state=BUSY;
 	  	nxttime=
			eap->now()
			+
			length/signalspeed+r1->len/throughput+protocoldelay;
		// if(1||(r1->len!=10)) 
		// {
		//	cout<<"COMMLINE "<<name<<": error";
		//	cout<<"\n" << eap->now() << " " 
		//		<< length/signalspeed+throughput*r1->len;
		//		cout<<"\nlength="<<length<<" signalspeed= "<<signalspeed
		//		<<" throughput= "<<throughput<<
		//		" qr->seed->len="<<r1->len;
		// };
 	  	eap->chain
	      (
  		       nxttime,
 		       NULL,
 		       this->eproc
	      );
		return NULL; // was missing: GCC 15 emits ud2 for fall-off-end
	}; // end process()

	void endprocess(void)
	{
	   // cout<<name<<"->endprocess\n";
  		eproc->request->tproc=eap->now();
   	onprocessed(eproc->request);
   	state=READY;
   	if (q->first!=NULL) processfirst();
	}; // end endprocess()

	void onprocessed(requestT *r)
	{
   	// cout<<this->next<<"->onprocessed\n\n";
	   tbusy=tbusy+r->tproc-r->trproc;
	   procrequests++;
		if(this->calc!=NULL) this->calc->accept(r);
		if(r->type==LOCALLOAD)
		{
			delete r;
			return;
		};
   	if(this->next!=NULL) { this->next->accept(r); }
   	else delete r; // discard the request if processor is not found
	};
	
	COMMLINE
		(eventarray *eap_, char *name, processT *next_, processT *prev_,
		double length, // length in meters
		double signalspeed, // speed of the signal in m/s
		timetype delaypererror, // delay per error in seconds
		double throughput, // bits per second
		double errorsperbit, // bit**-1
		double protocoldelay // seconds
		): processT(eap_,name,prev_,next_)
	{
		this->length=length;
		this->signalspeed=signalspeed;
		this->delaypererror=delaypererror;
		this->throughput=throughput;
		this->errorsperbit=errorsperbit;
		this->protocoldelay=protocoldelay;
	}; 
}; // end class COMMLINE

class ORB:public processT
{
	public:
	double delayperrequest; // a constant delay per request
	double throughput; // the throughput of ORB which is not loaded
	double marshaldelay; // delay because of marshaling/unmarshaling
							  // s/bit
	double decisiondelay; // time for the ORB to reach decision what to do
								// with the request
	double farcalldelay; // delay because of far calls if any;
							  // should be somehow distributed
	requestT *process(Queueelem<requestT> *qr)
	{
		timetype nxttime;
		requestT *r1;
	  	// cout<<this<<"->process\n";
	   if(state==BUSY)
	   {
	      cout<<"Error: processT::process: already BUSY\n";
	      exit(22);
	   };
	   eproc->request=qr->seed;
	   r1=q->remove(qr);
	  	r1->trproc=eap->now();
 	  	state=BUSY;
 	   nxttime=
			eap->now()
			+
			delayperrequest+r1->len/throughput+r1->len*marshaldelay;
		if(nxttime<eap->now()) cout<<"ORB: error"; 
 	  	eap->chain
	      (
  		       nxttime,
 		       NULL,
 		       this->eproc
	      );
		return NULL; // was missing: GCC 15 emits ud2 for fall-off-end
	}; // end process()

	void endprocess(void)
	{
	   // cout<<this<<"->endprocess\n";
  		eproc->request->tproc=eap->now();
   	onprocessed(eproc->request);
   	state=READY;
   	if (q->first!=NULL) processfirst();
	}; // end endprocess()

	void onprocessed(requestT *r)
	{
   	// cout<<this<<"->onprocessed\n";
	   tbusy=tbusy+r->tproc-r->trproc;
	   procrequests++;
		if(this->calc!=NULL) this->calc->accept(r);
		if(r->type==LOCALLOAD)
		{
			delete r;
			return;
		};
   	if(this->next!=NULL) this->next->accept(r);
   	else delete r; // discard the request if processor is not found
	};
	ORB
		(eventarray *eap_, char *name, processT *next_, processT *prev_,
		double delayperrequest,
		double throughput,
		double marshaldelay,
		double decisiondelay,
		double farcalldelay
		): processT(eap_,name,prev_,next_)
	{
		this->delayperrequest=delayperrequest;
		this->throughput=throughput;
		this->marshaldelay=marshaldelay;
		this->decisiondelay=decisiondelay;
		this->farcalldelay=farcalldelay;
		if (delayperrequest==CALCULATE) // calculate delayperrequest
			delayperrequest=decisiondelay;
	};
}; // end class ORB

class CS:public processT
{
	public:
	double delayperrequest; // a constant delay per request
	double throughput; // the throughput of ORB which is not loaded
	double marshaldelay; // delay because of marshaling/unmarshaling
							  // s/bit
	double decisiondelay; // time for the ORB to reach decision what to do
								// with the request
	double farcalldelay; // delay for remote calls if any;
							  // should be somehow distributed
	requestT *process(Queueelem<requestT> *qr)
	{
		timetype nxttime;
		requestT *r1;
	  if(state==BUSY)
	  {
	     cout<<"Error: processT::process: already BUSY\n";
	     exit(22);
	  };
	  eproc->request=qr->seed;
	  r1=q->remove(qr);
	  r1->trproc=eap->now();
 	  state=BUSY;
 	  nxttime=
			eap->now()
			+
			delayperrequest+r1->len/throughput+r1->len*marshaldelay;
	  if(nxttime<eap->now()) cout<<"CS: error";
 	  eap->chain
	      (
  		       nxttime,
 		       NULL,
 		       this->eproc
	      );
		return NULL; // was missing: GCC 15 emits ud2 for fall-off-end
	}; // end process()

	void endprocess(void)
	{
	   // cout<<this<<"->endprocess\n";
  		eproc->request->tproc=eap->now();
   	onprocessed(eproc->request);
   	state=READY;
   	if (q->first!=NULL) processfirst();
	}; // end endprocess()

	void onprocessed(requestT *r)
	{
   	// cout<<this<<"->onprocessed\n";
	   tbusy=tbusy+r->tproc-r->trproc;
	   procrequests++;
		if(this->calc!=NULL) this->calc->accept(r);
		if(r->type==LOCALLOAD)
		{
			delete r;
			return;
		};
   	if(this->next!=NULL) this->next->accept(r);
   	else delete r; // discard the request if processor is not found
	};
	CS
		(eventarray *eap_, char *name, processT *next_, processT *prev_,
		double delayperrequest,
		double throughput,
		double marshaldelay,
		double decisiondelay,
		double farcalldelay
		): processT(eap_,name,prev_,next_)
	{
		this->delayperrequest=delayperrequest;
		this->throughput=throughput;
		this->marshaldelay=marshaldelay;
		this->decisiondelay=decisiondelay;
		this->farcalldelay=farcalldelay;
		if (delayperrequest==CALCULATE) // calculate delayperrequest
			delayperrequest=decisiondelay;
	};
}; // end class CS

class CALC:public processT
{
	public:
	statsC Tproc_all;
	statsC Tprevproc;
	virtual void init(void)
	{
		Tproc_all.init();
		Tprevproc.init();
	};
	virtual void print(void)
	{
		cout<<"CALC : "<<name<<"\n";
		Tproc_all.print("Tproc_all");
		Tprevproc.print("Tprevproc");
		cout<<"\n";
	};
	virtual void accept(requestT *r)
	{
		if ( (r->type==CHAT1) || (r->type==CHAT2) )
		{
			// cerr<<r->tcreated<<" "<<r->tproc - r->tcreated<<"\n";
			Tproc_all.enter(r->tproc - r->tcreated);
			Tprevproc.enter(r->tproc - r->taccepted);
			// if ((Tproc_all.n%10)==0) this->print();
		};
		// delete r;
	};
	CALC(eventarray *eap_, char *name, processT *next_, processT *prev_)
		:processT(eap_,name,prev_,next_) {};
};


class CALCSTAT: public CALC,public statT
{
	public:
	void accept(requestT *r)
	{
		if ( (r->type==CHAT1) || (r->type==CHAT2) )
		{
			// cerr<<r->tcreated<<" "<<r->tproc - r->tcreated<<"\n";
			Tproc_all.enter(r->tproc - r->tcreated);
			Tprevproc.enter(r->tproc - r->taccepted);
			enter(r->tproc - r->tcreated);
			if ((Tproc_all.n%10)==0) printstat();
		};
		// delete r;
	};
	CALCSTAT
		(
			eventarray *eap_, char *name, processT *next_, processT *prev_,
			double Nmin_for_extract, double Nmax_for_extract, 
			double Nskip_for_extract, double dmax,
			double Nmin_in_dmax, long int NEventsHappenedPerState_MAX
		):CALC(eap_,name,next_,prev_)
	{
		initstatistics
		(
			eap_,
			Nmin_for_extract,
			Nmax_for_extract,
			Nskip_for_extract,
			dmax,
			Nmin_in_dmax,
			NEventsHappenedPerState_MAX
		);
	};
};


main()
{
	eventarray eap(50); // event handler

	// objects in the system and structure of the system
	COMMLINE CL1(&eap,"CL1",NULL,NULL,20000,1E8,0,100e6,1E-8,440e-6);
	COMMLINE CL2(&eap,"CL2",NULL,NULL,20000,1E8,0,100e6,1E-8,440e-6);
	COMMLINE CL3(&eap,"CL3",NULL,NULL,20000,1E8,0,100e6,1E-8,440e-6);
	COMMLINE CL4(&eap,"CL4",NULL,NULL,20000,1E8,0,100e6,1E-8,440e-6);
	ORB ORB1(&eap,"ORB1",NULL,NULL,CALCULATE,20e6,2e-6,1e-4,1e-3);
	ORB ORB2(&eap,"ORB2",NULL,NULL,CALCULATE,20e6,2e-6,1e-4,1e-3);
	CS CS1(&eap,"CS1",NULL,NULL,CALCULATE,1e6,2e-6,1e-4,1e-3);
		// statistics calculating objects
	CALC CALCCL1(&eap,"CALCCL1",NULL,NULL);
	CALC CALCCL2(&eap,"CALCCL2",NULL,NULL);
	CALC CALCCL3(&eap,"CALCCL3",NULL,NULL);
	CALCSTAT CALCCL4(&eap,"CALCCL4",NULL,NULL,10,10000,7,0.07,5,500000);
	CALC CALCORB1(&eap,"CALCORB1",NULL,NULL);
	CALC CALCORB2(&eap,"CALCORB2",NULL,NULL);
	CALC CALCCS1(&eap,"CALCCS1",NULL,NULL);
		// request generators
	requestgeneratorT RG1(&eap,"RG1",CHAT1,&CL1,30*1.0/2.0,8*50);
	requestgeneratorT RG2(&eap,"RG2",CHAT2,&CL1,30*1.0/2.0,8*50);
	requestgeneratorT RGLLCL1(&eap,"RGLLCL1",LOCALLOAD,&CL1,400,8*2e3);
	requestgeneratorT RGLLCL2(&eap,"RGLLCL2",LOCALLOAD,&CL2,400,8*2e3);
	requestgeneratorT RGLLCL3(&eap,"RGLLCL3",LOCALLOAD,&CL3,400,8*2e3);
	requestgeneratorT RGLLCL4(&eap,"RGLLCL4",LOCALLOAD,&CL4,400,8*2e3);
	requestgeneratorT RGLLORB1(&eap,"RGLLORB1",LOCALLOAD,&ORB1,100,8*100);
	requestgeneratorT RGLLORB2(&eap,"RGLLORB1",LOCALLOAD,&ORB2,100,8*100);
	requestgeneratorT RGLLCS1(&eap,"RGLLCS1",LOCALLOAD,&CS1,80,8*50);
	requestgeneratorT RGLLCS2(&eap,"RGLLCS2",LOCALLOAD,&CS1,160,8*3);

		// the rest of the structure of the system
	CL1.setnext(&ORB1); CL1.setcalc(&CALCCL1);
	ORB1.setnext(&CL2); ORB1.setcalc(&CALCORB1);
	CL2.setnext(&CS1); CL2.setcalc(&CALCCL2);
	CS1.setnext(&CL3); CS1.setcalc(&CALCCS1);
	CL3.setnext(&ORB2); CL3.setcalc(&CALCCL3);
	ORB2.setnext(&CL4); ORB2.setcalc(&CALCORB2);
	CL4.setnext(NULL); CL4.setcalc(&CALCCL4);

	cout.setf(ios::scientific); // exponential format of floating point
	cerr.setf(ios::scientific); // exponential format of floating point

	// try
	// {
	for( double N=1; N <=240000; N+=2000)
	{
		RGLLCL1.setN(N);
		RGLLCL2.setN(N);
		RGLLCL3.setN(N);
		RGLLCL4.setN(N);
		CALCCL4.initstatistics(CALCCL4.statT::eap,10,10000,10,0.05,5,500000);
		for(	long int i = 1; 
			(i<=10000000) && !statT::lastcreated->allstatTSTOP();
			i++)
			eap.happen();
		cout<<N<<" "<<CALCCL4.stat.av<<" "<<CALCCL4.stat.d()<<"\n";
	};

	// }
	// catch (char *c)
	// {
	// 	cout<<"Caught char * exception:\n  "<<c<<"\n";
	// }
	// catch ( ... )
	// {
	// 	cout<<"Caught unknown exception.\n";
	// };
	CL4.printallbusy();
	cerr<<"Time is "<<eap.now()<<"\n";
};

