#include "../EVENT/event.h"

class ORB
{
	public:
	class Object;
	class Request;
	class Service;
	eventarray *eap;
	void rcvrequest(void * data);
	void sndrequest(void * data);
	void rcvanswer(void * data);
	void sndanswer(void * data);
};

void ORB::rcvrequest(void * data)
{
/* receives a request from a client object */
};
void ORB::sndrequest(void * data)
{
/* sends a request to a server object */
};
void ORB::rcvanswer(void * data)
{
/* receives an answer from a server object */
};
void ORB::sndanswer(void * data)
{
/* sends an answer to a client object */
};
	
class ORB::Object
{
};

class ORB::Request
{
};

class ORB::Service
{
};

void main(void)
{
};
	

