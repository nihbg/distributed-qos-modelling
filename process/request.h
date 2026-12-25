// 980825, NSH
// needs 'enum reqtypeT' to be defined before inclusion of this

#include "../EVENT/event.h"

#ifndef REQUEST_H
#define REQUEST_H

typedef long int reqlenT;
typedef long int reqidT;

// class reqlenT:public long int {};
// class reqidT:public long int {};

reqidT uniqueid(void)
{
	// returns a unique request id
	static long int un=0L;
	return un++;
};

class requestT
{
	public:
	reqidT id;
	timetype tcreated;	// time when request was created
	timetype tproc; 	// time of finished processing, 
							// for the current processor
	timetype taccepted;	// time when request was accepted by the
								// current processor
	reqlenT len;	// length of the data of the request, used for calculating
						// parameters of processing
	void *data;	// data born by the request
	reqtypeT type;	// type of request; used to determine how request
						// will be processed
	eventarray *eap;	// eventarray for syncronisation
	requestT(eventarray *eap, reqlenT len_, reqtypeT type_);	// constructor
};

requestT::requestT(eventarray *eap, reqlenT len_, reqtypeT type_)
{
	id=uniqueid();
	this->eap=eap;
	tcreated=eap->now();
	tproc=0.0;
	taccepted=0.0;
	this->type=type_;
	this->len=len_;
};
	

#endif
