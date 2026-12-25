#include <iostream.h>


class A
{
	public:
	int r;
	int (A::*f)(int);
	int (A::*g)(int);
	int (A::*h)(int);
	int p(int i);
	int q(int i);
	A::A();

};

A::A()
{
	f=&q;
};

int A::p(int i)
{
	return f(i);
};

int A::q(int i)
{
	return 3*i;
};

int p(int l)
{
	return l;
};

main()
{
A a;
cout<<a.p(4)<<"\n";
cout<<a.g<<"\n";
cout<<a.h<<"\n";
};

