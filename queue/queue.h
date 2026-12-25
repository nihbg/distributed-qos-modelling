// queue.h
// NSH , 980824
// for queues processing

#include <stdlib.h>
#include <iostream.h>

#ifndef QUEUE_H
#define QUEUE_H

#define MAX_LEN_OF_QUEUE 10000

template <class QType> class Queueelem
{
	public:
	QType *seed;
	Queueelem<QType> *next;
	Queueelem<QType> *prev;
	Queueelem<QType>(void);
	void print(void)
	{
		cerr<<"{this="<<this<<" seed="<<seed<<
			" next="<<next<<" prev="<<prev<<"}\n";
	};
};

template <class QType> Queueelem<QType>::Queueelem(void)
{
};

template <class QType> class Queue
{
	public:
	Queueelem<QType> *first;
	Queueelem<QType> *last;
	long int n_elements;
	Queueelem<QType> *random() {return NULL;};
	void pushFIFO(QType *seed);
	QType *pool(void);
	QType *remove(Queueelem<QType> *elem);
	Queue<QType>(void);
	void print(void);
};

template <class QType> void Queue<QType>::print(void)
{
	cerr<<"Queue:"<<this<<"\n";
	cerr<<"{\n";
	for(Queueelem<QType> *i=this->first; i!=NULL; i=i->next)
		i->print(); 
	cerr<<"}\n";
};

template <class QType> Queue<QType>::Queue(void)
{
	first=last=NULL;
	n_elements=0;
};

template <class QType> void Queue<QType>::pushFIFO(QType *seed_)
{
	n_elements++;
	if (n_elements>MAX_LEN_OF_QUEUE) 
	{
		cerr<<"Error: Queue::pushFIFO: n_elements > MAX_LEN_OF_QUEUE";
		cerr<<n_elements<<" > "<<MAX_LEN_OF_QUEUE<<"\n";
		exit(25);
	};
	Queueelem<QType> *oldlast=this->last;
	this->last = new Queueelem<QType>();
	this->last->next=NULL;
	this->last->prev=oldlast;
	this->last->seed=seed_;
	if (oldlast!=NULL) oldlast->next=this->last;
	else first=last;
};

template <class QType> QType *Queue<QType>::remove(Queueelem<QType> *elem)
{
	n_elements--;
	QType *result;
	if (elem==NULL) return NULL;
	if (elem->next!=NULL) elem->next->prev=elem->prev;
	else last=elem->prev;
	if (elem->prev!=NULL) elem->prev->next=elem->next;
	else first=elem->next;
	result=elem->seed;
	delete elem;
	return result;
}

template <class QType> QType *Queue<QType>::pool(void)
{
	return remove(this->first);
};

#endif
