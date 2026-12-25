
enum reqtypeT {type1};

#include "proc.h"

main()
{
	eventarray eap(10);
	requestT r(& eap,100,type1);	
	procT p1(&eap, NULL, NULL);
	procT p2(&eap, &p1, NULL); p1.next=&p2;
	p1.accept(&r);
	p1.q->print();
	p2.q->print();
	p1.onprocessed(p1.processfirst());
	p1.q->print();
	p2.q->print();
};
