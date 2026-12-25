
// NSH, 980826
// distributions

#ifndef DISTR_H
#define DISTR_H

#include <math.h>

double expdistr(double lambd, double p)
{
	return -log(1-p)/lambd;
};

double cexpdistr(double lambd, double p, double limit)
{
	double result;
	return (result=-log(1-p)/lambd)<=limit?result:limit;
};

#endif

