
#include <iostream.h>

main()
{
	double *d;
	long int i;
	for(i=1; i<=100000000; i++)
	{
		d = new double;
		delete d;
	};
	cout<<i<<"\n";
};
