#include <iostream.h>

void main(void)
{
	int a=1,b=2;
	int *ap=&a;
	int &ar=*ap;
	cout<<"\n"<<ar<<"\n";
	ap=&b;
	cout<<"\n"<<ar<<"\n";

};

