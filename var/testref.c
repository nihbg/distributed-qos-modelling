#include <iostream.h>

main()
{
	int y=6;
	int a=10;
	int & b=a;
	int &c=y;
cout<<"Point 1: "<<"a="<<a<<" b="<<b<<" c="<<c<<" y="<<y<<"\n";
b++;c++;
cout<<"Point 1: "<<"a="<<a<<" b="<<b<<" c="<<c<<" y="<<y<<"\n";
c=a;
b++;
cout<<"Point 1: "<<"a="<<a<<" b="<<b<<" c="<<c<<" y="<<y<<"\n";
cerr<<"shit";

};


