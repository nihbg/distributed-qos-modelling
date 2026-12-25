#include <math.h>
#include <iostream.h>

#ifndef STATISTICS_H
#define STATISTICS_H

#include "Student.h"
   
class statsC 
{ 
	public:
		double sum;    /* sum of the entries */
		double sumsq;  /* sum of the squares of entries */
		long int n;    /* number of entries */
	public:	
		double av;     /* average value of entries */

	virtual void enter(double xi)
	{
		n+=1;
		sum+=xi;
		sumsq+=(xi*xi);
		av=sum/n;

	};



	virtual void print( char *s)
	{
		cerr<<"\n"<<s<<"\n n = "<<n<<"\n av = "<<av
		<<"\n sqD = "<<sqD() 
		<<"\n d = "<<d()<<"\n";
	};

	virtual void init()
	{
		n=0;
		sum=0;
		sumsq=0;
		av=0;
	};
	virtual double d(void) // deviation, defined if n>=2
	{
		double result, sqr1;
		if (n>=2)
		{
			sqr1=(fabs(sumsq-av*sum) /(n-1)/(n));
			result=sqrt(sqr1)*StudentCoeff(n-1,0.95);
		}
   	else
		{
			cerr<<"\nwarning: statsC::d: n<=2. d substituted with 1.0e+10\n";
			result = 1.0e+10;
		};
		return result; 
	};
	virtual double D(void)
	{
		if (n>0) return sumsq/n-av*av;
		else 
		{
			cerr<<"warning: statsC:D : n<=0\n";
			return 10e+10;
		};
	};
	virtual double sqD(void)
	{
		return sqrt(D());
	};
	
	statsC(void) {init();};

}; /* endclass statsC */

#endif
