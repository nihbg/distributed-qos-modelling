
enum reqtypeT {type1};

#include "../proc/proc.h"
#include "../reqgen/reqgen.h"

main()
{
	eventarray eap(10);
	procT p1(&eap, NULL, NULL);
	procT p2(&eap, &p1, NULL);
	requestgeneratorT rg(&eap,&p1,10,10);
	p1.next=&p2;
	eap.happen();
	eap.happen();
	eap.happen();
	p1.q->print();
	p2.q->print();
	p1.onprocessed(p1.processfirst());
	p1.q->print();
	p2.q->print();
};
