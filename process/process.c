
enum reqtypeT {type0=0,type1,type2};

#include "../process/process.h"
#include "../reqgen/reqgen.h"

main()
{
	rndmize();
	eventarray eap(100);
	processT p2(&eap, NULL, NULL);
	processT p1(&eap, NULL, &p2);
	requestgeneratorT rg(&eap,type0,&p1,10.0,12.0);
	for(long int i=1; i<=4000000; i++) 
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
