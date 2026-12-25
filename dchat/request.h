// requesttype header NSH,980821

#ifndef REQUEST_H
#define REQUEST_H

#include "../EVENT/event.h"

class requestT;
typedef long int requestidT;

enum requeststateT
{
	requested,
	processed,
	rejected,
	delayed
};

class requestT
{
	public:
	requestidT id;
	requeststateT state;
	dobjT *requestor;
	dobjT *processor;
	void *requestdata;	
	void *answerdata;
	timetype requesttime;
		// time when request was issued
	timetype proctime;
		// time when request was completely processed
};

#endif
