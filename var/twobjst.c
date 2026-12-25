
#include <iostream.h>

class a
{
	public:
	int u(void);
	int uu;
	a();
};

int a::u(void)
{
	int b;
	return uu++;
};

a::a()
{
	uu=0;
};

main()
{
	a dd;
	a ff;
	cout<<dd.u()<<"\n";
	cout<<dd.u()<<"\n";
	cout<<ff.u()<<"\n";
};
