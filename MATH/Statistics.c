#include <math.h>
#include <iostream.h>

#ifdef STUDENT_H
#else
#include "Student.h"
#endif
   
class statsC 
{ 
	public:
		double sum;    /* sum of the entries */
		double sumsq;  /* sum of the squares of entries */
		long int n;    /* number of entries */
	private:	
		double d;      /* deviation of entries , case n>=2 */
	public:	
		double av;     /* average value of entries */

	void enter(double xi)
		{
		n+=1;
		sum+=xi;
		sumsq+=(xi*xi);
		av=sum/n;
		if (n>=2)
			d=sqrt(((sumsq-2*av*sum +n*av*av) /
			(n-1)/(n)))*StudentCoeff(n-1,0.95);
   		else d=av*av;
		};



	void print( char *s)
		{
		cout<<"\n\n"<<s<<"\n n = "<<n<<"\n av = "<<
		av<<"\n d = "<<d<<"\n";
		};

	void init()
		{
		n=0;
		sum=0;
		sumsq=0;
		av=0;
		d=0;
		};
	double getd(void) { return (n>=2) ? d : 1.0e+10; };

}; /* endclass statsC */


main() {
statsC a;
a.init();
a.enter(2);
a.enter(4);
a.enter(5);
a.print("");
};


