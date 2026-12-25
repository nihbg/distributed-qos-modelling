/**/
#include <iostream.h> /* remove this */
#include <stdlib.h> /* includes exit(int) */

/* NSH, 1998 */
/* An event handler for my Diploma Works */
/* similar to my last term's ttd project event handler */

#define timetype double


class eventproc;
class event
{
   public:
	  event * prev, * next;
	  timetype time;
	  void * data;
	  eventproc * proc;

	  void print()
	  {
		 cerr<<"event::print:";
		 cerr<<"{this,prev,next,time,data,proc}={"
			<<this<<","<<prev<<","<<next<<","<<time<<",";
		 cerr<<data<<","<<proc<<"}\n";
	  };
	  event()
	  {
		 prev=NULL; next=NULL; time=0; data=NULL; proc=NULL;
	  };
};

class eventarray
{
   public:
	  long int NEvents;
	  event * array;
	  event FREE[1],ENGA[1];
	  eventarray(long int NEventsInArray)
	  {
		 NEvents=NEventsInArray;
		 if(NEvents<1)
		 {
			cerr<<"eventarray::eventarray: Too few NEvents\n";
			exit(2);
		 };
		 array=new event [NEvents];
		 if (array==NULL)
		 {
			cerr<<"eventarray::eventarray: Failed to new event[]\n";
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
	  void print(void)
	  {
		 cerr<<"ENGA:"; ENGA->print();
		 cerr<<"FREE:"; FREE->print();
		 for(long int i=0; i<NEvents; i++)
		 {
			cerr<<i<<":"; array[i].print();
		 };
	  };
	  void printenga(void)
	  {
		 cerr<<"Engaged event chain:\n";
		 ENGA->print();
		 cerr<<"{\n";
		 for(event *p=ENGA->next; p!=ENGA; p=p->next)
		 {
			p->print();
		 };
		 cerr<<"};";
	  };
	  void printfree(void)
	  {
		 cerr<<"Free event chain:\n";
		 FREE->print();
		 cerr<<"{\n";
		 for(event *p=FREE->next; p!=FREE; p=p->next)
		 {
			p->print();
		 };
		 cerr<<"};";
	  };
#define MAXEVENTSCHUNKED 10000
	  void chunk(long int ch)
	  {
		 static long int NEventsChunked=0;
		 event *p;
		 if(NEventsChunked>=MAXEVENTSCHUNKED)
		 {
			cerr<<"eventarray::chain: Too many events chunked\n";
			exit(4);
		 };
		 p = new event[ch];
		 if(p==NULL)
		 {
			cerr<<"eventarray::chain: Couldn't allocate event chunk\n";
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

};

class eventproc
{
   public:
	  event * rechain(event *p);
	  event * chain(timetype,void *,eventproc * );
	  event * remove(event *p);
	  event * happen(void);
	  event * recalc(timetype,void *,eventproc * ){  cerr<<"recalc()"; exit(0);  };
	  eventarray *eap;
	  eventproc( eventarray *e) {  eap=e;  };
};

event * eventproc::rechain(event *p)
{
   event *i;
   if( (p==eap->FREE)||(p==eap->ENGA))
   {
	  cerr<<" eventproc::rechain: Error: cannot rechain ENGA or FREE events.\n";
	  exit(6);
   }
   if( (p->next!=NULL) && (p->prev!=NULL) )
   {	/* unchain the event */
	  p->next->prev=p->prev;
	  p->prev->next=p->next;
   };
   for (i=eap->ENGA->prev; i!=eap->ENGA; i=i->prev)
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

event * eventproc::chain(timetype t,void *d ,eventproc *evpr)
{
   event *p,*i;
   if(eap->FREE->next==eap->FREE)
   {
	  cerr<<"eventproc::chain: No more free events. Trying to allocate memo for more~\n";
	  eap->chunk(50);
   };
/* set the event's time, data, processor */
	  p=eap->FREE->next;
   p->time=t;
   p->data=d;
   p->proc=evpr;
   return rechain(p);
}; /* end of eventproc::chain(timetype t,void *d ,eventproc *evpr) */

event * eventproc::remove(event *p)
{
/* unchain p */
	  if( (p==eap->FREE)||(p==eap->ENGA))
	  {
		 cerr<<" eventproc::remove: Error: cannot remove ENGA or FREE events.\n";
		 exit(7);
	  }
   p->next->prev=p->prev;
   p->prev->next=p->next;
/* chain p in the free chain */
	  p->next=eap->FREE->next;
   p->prev=eap->FREE;
   p->next->prev=p;
   p->prev->next=p;
/* lose the data of the event */
	  p->time=0;
   p->proc=NULL;
   p->data=NULL;
};

event * eventproc::happen(void)
{
   if (eap->ENGA->next==eap->ENGA)
   {
	  cerr<<"eventproc::happen: Error: no events to happen \n";
	  exit(7);
   };
/* here V put a statement for increasing the time to eap->ENGA->next->time */
/* and execute a script using eap->ENGA->next->data */
	  remove(eap->ENGA->next);
};

main()
{
   eventarray * eap;
   eventproc * evp1;
   event *ep;

   eap=new eventarray(10);
   evp1=new eventproc(eap);
   eap->print();
   ep=evp1->chain(2.0,NULL,evp1);
   evp1->chain(3.0,NULL,evp1);
   evp1->chain(1.5,NULL,evp1);
   eap->printenga();
   evp1->remove(ep);
   eap->printenga();

};

