/**/
/* event.h */

#ifndef EVENT_H
#define EVENT_H

#include <iostream.h>		/* remove this */
#include <stdlib.h>		/* includes exit(int) */

/* NSH, 1998 */
/* An event handler for my Graduation Works */
/* similar to my last term's ttd project event handler */
/* event.h extracted from ser_cli.c example 980611 */

#define timetype double

class event;
class eventproc;
class eventarray;

class eventproc
{
	public:
	virtual void onhappen (void);
	virtual void onhappen (event *ep);
	eventproc (void);
};

void eventproc::
onhappen (void)
{
  cerr << "Happen\n";
};

void eventproc::
onhappen (event *ep)
{
  cerr << "Happen\n";
};

eventproc::eventproc (void)
{
  /* empty */
};

class event
{
  public:
  event * prev, *next;
  timetype time;
  void *data;
  eventproc *proc;
    event ();
  void print ();
};

event::event ()
{
  prev = NULL;
  next = NULL;
  time = 0;
  data = NULL;
};

void event::print ()
{
  cerr << "event::print:";
  cerr << "{this,prev,next,time,data,proc}={"
    << this << "," << prev << "," << next << "," << time << ",";
  cerr << data << "," << proc << "}\n";
};


class eventarray
{
  public:
  long int NEvents;
  long int NEventsHappened; // counter of events
  event *array;
  event FREE[1], ENGA[1];
  timetype now (void);
  eventarray (long int NEventsInArray);
  void print (void);
  void printenga (void);
  void printfree (void);
  private:
  void chunk (long int ch);
  public:
  event * rechain (event * p);
  event *chain (timetype, void *, eventproc *);
  event *remove (event * p);
  event *happen (void);
  event *recalc (timetype, void *, eventproc *)
  {
    cerr << "recalc()";
    exit (0);
  };
  /* eventarraytime=ENGA->time */
};

timetype eventarray::now (void)
{
  return ENGA->time;
};

eventarray::eventarray (long int NEventsInArray)
{
  NEvents = NEventsInArray;
  NEventsHappened=0L;
  if (NEvents < 1)
    {
      cerr << "eventarray::eventarray: Too few NEvents\n";
      exit (2);
    };
  array = new event[NEvents];
  if (array == NULL)
    {
      cerr << "eventarray::eventarray: Failed to new event[]\n";
      exit (1);
    };
  for (long int i = 1; i < NEvents; i++)
    {
      array[i - 1].next = &(array[i]);
      array[i].prev = &(array[i - 1]);
    };
  array[0].prev = FREE;
  array[NEvents - 1].next = FREE;
  FREE->next = &(array[0]);
  FREE->prev = &(array[NEvents - 1]);
  FREE->data = NULL;
  FREE->proc = NULL;
  FREE->time = 0;
  ENGA->next = ENGA;
  ENGA->prev = ENGA;
  ENGA->data = NULL;
  ENGA->proc = NULL;
  ENGA->time = 0;
};				/* end of eventarray::eventarray() */

void eventarray::print (void)
{
  cerr << "ENGA:";
  ENGA->print ();
  cerr << "FREE:";
  FREE->print ();
  for (long int i = 0; i < NEvents; i++)
    {
      cerr << i << ":";
      array[i].print ();
    };

};

void eventarray::printenga (void)
{
  cerr << "Engaged event chain:\n";
  ENGA->print ();
  cerr << "{\n";
  for (event * p = ENGA->next; p != ENGA; p = p->next)
    {
      p->print ();
    };
  cerr << "};\n";
};

void eventarray::printfree (void)
{
  cerr << "Free event chain:\n";
  FREE->print ();
  cerr << "{\n";
  for (event * p = FREE->next; p != FREE; p = p->next)
    {
      p->print ();
    };
  cerr << "};\n";
};

#define MAXEVENTSCHUNKED 10000

void eventarray::chunk (long int ch)
{
  static long int NEventsChunked = 0;
  event *p;
  if (NEventsChunked >= MAXEVENTSCHUNKED)
    {
      cerr << "eventarray::chain: Too many events chunked\n";
      exit (4);
    };
  p = new event[ch];
  if (p == NULL)
    {
      cerr << "eventarray::chain: Couldn't allocate event chunk\n";
      exit (5);
    };
  NEventsChunked += ch;
  NEvents += ch;
  for (long int i = 1; i < ch; i++)
    {
      p[i - 1].next = &(p[i]);
      p[i].prev = &(p[i - 1]);
    };
  p[0].prev = FREE;
  p[ch - 1].next = FREE;
  FREE->next = &(p[0]);
  FREE->prev = &(p[ch - 1]);
};				/* end chunk() */



event *eventarray::rechain (event * p)
{
  event *i;
  if ((p == FREE) || (p == ENGA))
    {
      cerr <<
	" eventarray::rechain: Error: cannot rechain ENGA or FREE events.\n";
      exit (6);
    };
  if (this->now () > p->time)
    {
      cerr <<
	" eventarray::rechain: Error: event is too old to be rechained.\n";
      p->print ();
      ENGA->print ();
      exit (9);
    };
  if ((p->next != NULL) && (p->prev != NULL))
    {				/* unchain the event */
      p->next->prev = p->prev;
      p->prev->next = p->next;
    };
  for (i = ENGA->prev; i != ENGA; i = i->prev)
    {
      if (p->time >= i->time)
	break;
    };
  /* chain the new event after event i */
  p->next = i->next;
  p->prev = i;
  p->prev->next = p;
  p->next->prev = p;
  return p;
};

event *eventarray::chain (timetype t, void *d, eventproc * evpr)
{
  event *p, *i;
  if (FREE->next == FREE)
    {
      cerr << "eventarray::chain: No more free events.";
      cerr << " Trying to allocate memo for more~\n";
      chunk (50);
    };
  /* set the event's time, data, processor */
  p = FREE->next;
  p->time = t;
  p->data = d;
  p->proc = evpr;
  return rechain (p);
};				/* end of eventarray::chain(timetype t,void *d ,eventproc *evpr) */

event *eventarray::remove (event * p)
{
  /* unchain p */
  if ((p == FREE) || (p == ENGA))
    {
      cerr <<
	" eventarray::remove: Error: cannot remove ENGA or FREE events.\n";
      exit (7);
    }
  p->next->prev = p->prev;
  p->prev->next = p->next;
  /* chain p in the free chain */
  p->next = FREE->next;
  p->prev = FREE;
  p->next->prev = p;
  p->prev->next = p;
  /* lose the data of the event, doesn't matter */
  p->time = 0;
  p->proc = NULL;
  p->data = NULL;
  return p; // was missing: GCC 15 emits ud2 for fall-off-end
};

event *eventarray::happen (void)
{
  if (ENGA->next == ENGA)
    {
      cerr << "eventarray::happen: Error: no events to happen \n";
      exit (8);
    };
  if ((ENGA->next->time) < (this->now ()))
    {
      cerr << "eventarray::happen: Error: event is too old to happen \n";
      exit (10);
    };
  /* here V put a statement for increasing the time to ENGA->next->time */
  /* and execute a script using ENGA->next->data */
  ENGA->time = ENGA->next->time;
  if (ENGA->next->proc != NULL)
    ENGA->next->proc->onhappen (ENGA->next);
  remove (ENGA->next);
  NEventsHappened++;
  return ENGA->next; // was missing: GCC 15 emits ud2 for fall-off-end
};

#endif

/* end of event.h */
