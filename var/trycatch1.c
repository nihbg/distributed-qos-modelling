#include <iostream.h>

main()
{
	try
	{
		throw "test to throw char *\n";
	}
	catch (char*c)
	{
		cout<<c;
	};
};

