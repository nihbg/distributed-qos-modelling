
#include <iostream.h>
#include "queue.h"
main()
{
	long int i;
	cout<<"-------------------\n";
	Queue<int> q;
	int a=1;
	int b=4;
	cout<<"a\n";
	for(i=1; i<=1000000; i++) q.pushFIFO(&a);
	cout<<"b\n";
	for(i=1; i<=1000000; i++) q.pool();
	cout<<"\n"<<q.pool();

};

