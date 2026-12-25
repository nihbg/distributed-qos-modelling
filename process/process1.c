
enum reqtypeT {type0=0,type1,type2};

#include "../EVENT/event.h"
#include "../process/process.h"
#include "../reqgen/reqgen.h"

class process1T:public processT
{
	public:
	Queue<requestT> *q1; // a queue for waiting answer from other process
	void sendproc1(requestT *r);
	void acceptproc1(requestT *r);
	void accept(requestT *r);
	processT *next1;
	processT *prev1;
	process1T(eventarray *eap_, processT *next_, processT *prev_,
		processT *next1_, processT *prev1_);
};

process1T::process1T(eventarray *eap_, processT *next_, processT *prev_,
      processT *next1_, processT *prev1_)
		:processT(eap_,next_,prev_)
{
	next1=next1_;
	prev1=prev1_;
	q1 = new Queue<requestT>();
};

void process1T::accept(requestT *r)
{
	if (r->type==type2)
	{
		sendproc1(r);
		cout<<"type2\n";
	}
	else
	{
		accept(r);
		cout<<"#type2\n";
	};
};

void process1T::sendproc1(requestT *r)
{
	requestT *r1;
	q1->pushFIFO(r);
	r1=new requestT(eap,r->len,type1);
	next1->accept(r);
};

void process1T::acceptproc1(requestT *r)
{
	requestT *r1;
	delete r;
	r1=q1->pool();
	r1->type=type0;
	this->accept(r1);
};
	
main()
{
	rndmize();
	eventarray eap(100);
	processT p2(&eap, NULL, NULL);
	processT p1(&eap, NULL, &p2);
	process1T p3(&eap, &p1, &p2, &p1, &p2);
	requestgeneratorT rg(&eap,type0,&p1,10.0,12.0);
	requestgeneratorT rg1(&eap,type2,&p3,10.0,12.0);
	for(long int i=1; i<=40; i++) 
	{	
		eap.happen();
		// p1.q->print();
		// p2.q->print();
	};
	// for(int i=1; i<=30; i++) eap.happen();
	// p1.q->print();
	// p2.q->print();
	// eap.printenga();
};
