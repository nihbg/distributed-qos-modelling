#include <iostream.h> /* remove this */
#include <stdlib.h> /* includes exit(int) */

/* NSH, 1998 */
/* event handler for my Diploma Works */

#define timetype double

class event
{
	public:
		/* previous and next event in the chain */
	event * prev, * next;
		/* time of event's happening */
	timetype time;
		/* a pointer to the chain object to which the event belongs */
	void * chain;
	void print() 
	{
		cerr<<"event::print:";
		cerr<<"{prev,next,time}={"<<prev<<","<<next<<","<<time<<"}\n";
	};
	event() 
	{
		prev=NULL;
		next=NULL;
		time=0;
		chain=NULL;
	};	
};

class eventarray
{
	public:
		/* number of events in the array */
	long int NEvents;
		/* array of events */
	event * array;
		/* always pointing to the chain of free events,
		if there are no free events then pointer will be NULL */
	event * free;
		/* constructor; moves all events of array to the chain of free events */
	eventarray(long int NEventsInArray)
	{
		NEvents=NEventsInArray;
		array=new event [NEvents];
		if (array==NULL)
		{
			cerr<<"eventarray::eventarray: Failed to new event[]\n";
			exit(1);
		};
			/* prepare the free events' chain */
		for(long int i=1; i<NEvents; i++)
		{
			array[i-1].next=&(array[i]);
			array[i].prev=&(array[i-1]);
		};
			/* margins */
		array[0].prev=NULL; array[NEvents-1].next=NULL;
			/* pointer to the beginning of the free chain */
		free=&(array[0]);
	}; /* end of eventarray::eventarray() */
		
};

class eventchain
{
	public:
		/* previous and next chain in the superior chain */
	eventchain * prev,* next;
	eventchain * first, * last;	
		/* superior chain */
	eventchain * super;
		/* constructor. Chains the new chain to the superior chain with 
		address sup. If sup==NULL than this chain is main, which means
		it has no superior chain */
	eventchain(eventchain *sup)
	{
		super=sup;
		first=last=NULL;
		
	};
		/* chain an event 
		Returns a pointer to the chained event */
	event * chain(timetype)
	{
		
	};
		/* move an event to the free chain with no other effects 
		Returns a pointer to the removed event */
	event * remove(event *);
		/* move the first event of the superchain to the free chain
		, moves the time to the time of the event and executes
		a script representing the event's happening 
		Returns a pointer to the chained event */
	event * happen(void);
		/* rechain an event pointed by the event pointer for a new time 
		Returns a pointer to the rechained event */ 
	event * edit(event *, timetype);
		 

};

main() {
eventarray * eap;
eap=new eventarray(100);
cerr<<eap->NEvents<<" "<<eap->array[0].time<<" "<<eap->array[0].next<<" "<<eap->array[0].prev;

};

