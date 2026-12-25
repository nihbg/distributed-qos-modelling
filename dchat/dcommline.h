// NSH, 980821
// a header for a comm line
// defines its properties

#ifndef DCOMMLINE_H
#define DCOMMLINE_H
#include "dobj.h"


class commlineT:dobjT
{
	public:
	double errorsperframe;
	double errorsperbit;
	double errorsperbyte;
	
	timetype delay;
	
	timetype jitter;
	double jitterparm;
	
	commlineT(eventarray *eap_);
};

commlineT::commlineT(eventarray *eap_ )
{
};

#endif

