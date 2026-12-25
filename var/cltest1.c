#include <iostream.h>

class procT
{
	public:
	void accept(int *r);
	procT *next;
};

void procT::accept(int *r)
{
	cout<<"procT::accept("<<r<<"\n";
};

class proc1T:public procT
{
	public:
	void accept(int *r);
};

void proc1T::accept(int *r)
{
	cout<<"proc1T::accept("<<r<<"\n";
};

class c3
{
	public:
	procT *pp;
	int i;
	void rr(void)
	{
		pp->accept(&i); 
	};
};

main()
{
	int i=5;
	procT p;
	proc1T p1;
	c3 CC,C1;
	CC.pp=&p;
	C1.pp=&p1;
	CC.rr();
	C1.rr();
};

