#include <iostream.h>

class c1 
{
	public:
	int a,b;
	c1(void) {a=1;b=2;};
	void f(void) { cout<<"\nc1.f:a+b="<<a+b<<"\n"; };
};

class c2 : public c1 
{
	public:
	double p;
	void f(void) { cout<<"\nc2.f:a-b="<<a-b<<"\n"; };
	void f1(void) { c1::f() ;};
};

class c3 : public c2
{
	public:
	long double l;
	void f(void) { cout<<"\nc3.f:a*b="<<a*b<<"\n"; };
};

void main(void)
{
	c1 o1;
	c2 o2;
	c3 o3;

	o1.f();
	o2.f();

	((c1)o2).f();

	((c3)o3).f();
	((c2)o3).f();
	((c1)o3).f();

};
