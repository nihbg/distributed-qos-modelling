/**/
#include <iostream.h> /* remove this */
#include <stdlib.h> /* includes exit(int) */

/* NSH, 1998 */
/* An event handler for my Graduation Works */
/* similar to my last term's ttd project event handler */
/* derived from event2.c edition 980606 */

/* debuglevel */
#define DbL 1

#define timetype double

class event;
class eventproc;
class eventarray;

class eventproc
{
public:
	virtual void onhappen(void);
	eventproc(void);
};

void eventproc::onhappen(void)
{
	cout<<"Happen\n";
};
eventproc::eventproc(void)
{
	/* empty */
};

class event
{
	public:
	event * prev, * next;
	timetype time;
	void * data;
	eventproc * proc;
	event::event();
	void event::print();
};

event::event() 
{
	prev=NULL; next=NULL; time=0; data=NULL; 
};	

void event::print() 
{
	cout<<"event::print:";
	cout<<"{this,prev,next,time,data,proc}={"
	<<this<<","<<prev<<","<<next<<","<<time<<",";
	cout<<data<<","<<proc<<"}\n";
};


class eventarray 
{
	public:
	long int NEvents;
	event * array;
	event FREE[1],ENGA[1];
	eventarray::eventarray(long int NEventsInArray);
	void eventarray::print(void);
	void eventarray::printenga(void);
	void eventarray::printfree(void);
	private:
	void eventarray::chunk(long int ch);
	public:
	event * rechain(event *p);
	event * chain(timetype,void *,eventproc * );
	event * remove(event *p);
	event * happen(void);
	event * recalc(timetype,void *,eventproc * ){ cout<<"recalc()"; exit(0); };
	/* eventarraytime=ENGA->time */
};

eventarray::eventarray(long int NEventsInArray)
{
	NEvents=NEventsInArray;
	if(NEvents<1)
	{
		cout<<"eventarray::eventarray: Too few NEvents\n";
		exit(2);
	};
	array=new event [NEvents];
	if (array==NULL)
	{
		cout<<"eventarray::eventarray: Failed to new event[]\n";
		exit(1);
	};
	for(long int i=1; i<NEvents; i++)
	{
		array[i-1].next=&(array[i]);
		array[i].prev=&(array[i-1]);
	};
	array[0].prev=FREE; array[NEvents-1].next=FREE;
	FREE->next=&(array[0]); FREE->prev=&(array[NEvents-1]);
	FREE->data=NULL; FREE->proc=NULL; FREE->time=0; 
	ENGA->next=ENGA; ENGA->prev=ENGA; 
	ENGA->data=NULL; ENGA->proc=NULL; ENGA->time=0; 
}; /* end of eventarray::eventarray() */
void eventarray::print(void)
{
	cout<<"ENGA:"; ENGA->print();
	cout<<"FREE:"; FREE->print();
	for(long int i=0; i<NEvents; i++)
	{
		cout<<i<<":"; array[i].print();
	};
	
};

void eventarray::printenga(void)
{
	cout<<"Engaged event chain:\n";
	ENGA->print();
	cout<<"{\n";
	for(event *p=ENGA->next; p!=ENGA; p=p->next)
	{
		p->print();
	};
	cout<<"};\n";
};

void eventarray::printfree(void)
{
	cout<<"Free event chain:\n";
	FREE->print();
	cout<<"{\n";
	for(event *p=FREE->next; p!=FREE; p=p->next)
	{
		p->print();
	};
	cout<<"};\n";
};

#define MAXEVENTSCHUNKED 10000

void eventarray::chunk(long int ch)
{
	static long int NEventsChunked=0;
	event *p;
	if(NEventsChunked>=MAXEVENTSCHUNKED) 
	{
		cout<<"eventarray::chain: Too many events chunked\n";
		exit(4);
	};
	p = new event[ch];
	if(p==NULL) 
	{
		cout<<"eventarray::chain: Couldn't allocate event chunk\n";
		exit(5);
	};
	NEventsChunked+=ch;
	NEvents+=ch;
	for(long int i=1; i<ch; i++)
	{
		p[i-1].next=&(p[i]);
		p[i].prev=&(p[i-1]);
	};
	p[0].prev=FREE; p[ch-1].next=FREE;
	FREE->next=&(p[0]); FREE->prev=&(p[ch-1]);
}; /* end chunk() */	



event * eventarray::rechain(event *p)
{
	event *i;
	if( (p==FREE)||(p==ENGA)) 
	{
		cout<<" eventarray::rechain: Error: cannot rechain ENGA or FREE events.\n";
		exit(6);
	}	
	if( (p->next!=NULL) && (p->prev!=NULL) )
	{	/* unchain the event */
		p->next->prev=p->prev;
		p->prev->next=p->next;
	};
	for (i=ENGA->prev; i!=ENGA; i=i->prev) 
	{
		if (p->time>=i->time) break;
	};
	/* chain the new event after event i */
	p->next=i->next;
	p->prev=i;
	p->prev->next=p;
	p->next->prev=p;
	return p;
};

event * eventarray::chain(timetype t,void *d ,eventproc *evpr)
{
	event *p,*i;
	if(FREE->next==FREE)
	{
		cout<<"eventarray::chain: No more free events. Trying to allocate memo for more~\n";
		chunk(50);
	};
	/* set the event's time, data, processor */ 
	p=FREE->next;
	p->time=t; 
	p->data=d; 
	p->proc=evpr;
	return rechain(p);
}; /* end of eventarray::chain(timetype t,void *d ,eventproc *evpr) */

event * eventarray::remove(event *p)
{
	/* unchain p */
	if( (p==FREE)||(p==ENGA)) 
	{
		cout<<" eventarray::remove: Error: cannot remove ENGA or FREE events.\n";
		exit(7);
	}	
		p->next->prev=p->prev;
	p->prev->next=p->next;
	/* chain p in the free chain */
	p->next=FREE->next;
	p->prev=FREE;
	p->next->prev=p;
	p->prev->next=p;
	/* lose the data of the event */
	p->time=0;
	p->proc=NULL;
	p->data=NULL;
};

event * eventarray::happen(void)
{
	if (ENGA->next==ENGA)
	{
		cout<<"eventarray::happen: Error: no events to happen \n";
		exit(7);
	};
	/* here V put a statement for increasing the time to ENGA->next->time */
	/* and execute a script using ENGA->next->data */
	ENGA->time=ENGA->next->time;
	if ( ENGA->next->proc!=NULL )ENGA->next->proc->onhappen();
	remove(ENGA->next);
};

/***********************************************************************************/
/*                                 client/server                                   */

class server;
class client;

class requestdata
{
	public:
	server *s;
	client *c;
	double x;
};

class answerdata
{
	public:
	client *c;
	server *s;
	double sinx;
};

class server
{
	public:
	long int counter;
	eventarray * eap;
	server(eventarray * eap1);
	void procrequest(void * data);
};

class client
{
	public:
	double x;
	double sinx;
	enum {OK,NOK} ok;
	eventarray * eap;

	client(eventarray * eap1);
	void keyx(void);
	void printsinx(void);
	void sendrequest(server *s);
	void receiveanswer(void * data);
};
	
server::server(eventarray * eap1)
{
	eap = eap1;
	counter=0L;
};

void server::procrequest(void * data)
{
/* this one should process the request and send back the result */
	class epserver:public eventproc
	{
		public:
		answerdata ad;
		void onhappen(void)
		{
			(ad.c)->receiveanswer( (void *) &(this->ad) );
		};
	};
	requestdata * rd;
	static epserver eps;

	rd = (requestdata *) data;
	eps.ad.s=rd->s;
	eps.ad.c=rd->c;
	eps.ad.sinx=sin(rd->x);
		
	eap->chain(eap->ENGA->time+0.1,NULL,&eps);
};


client::client(eventarray * eap1)
{
	eap = eap1;
	x=0.0;
	sinx=0.0;
	ok=NOK;
};

void client::keyx(void)
{
	ok = NOK;
	cout<<"\nclient: Enter x : ";
	cin>>x;
	cout<<"\n; status set to NOK\n";
};

void client::printsinx(void)
{
	if (ok==OK)
		cout<<"sin("<<x<<")="<<sinx<<"\n";
	else
		cout<<"printsinx: ok!=OK\n";
};

void client::sendrequest(server *sp)
{
	class epclient:public eventproc
	{
		public:
		requestdata rd;
		void onhappen(void)
		{
			(rd.s)->procrequest( (void *) &(this->rd) );
		};
	};
	static epclient epc;	
	epc.rd.c=this;
	epc.rd.s=sp;
	epc.rd.x=x;
	eap->chain(eap->ENGA->time+0.1,NULL,&epc);
};

void client::receiveanswer(void * data)
{
	answerdata * ad;
	ad = (answerdata *) data;
	sinx=ad->sinx;
	ok = OK;
};


main() 
{
eventarray ea(10);
eventarray * eap=&ea;
client c(eap);
server s(eap);

c.keyx();
c.printsinx();
c.sendrequest(&s);
c.printsinx();
eap->happen();
c.printsinx();
eap->happen();
c.printsinx();

};

