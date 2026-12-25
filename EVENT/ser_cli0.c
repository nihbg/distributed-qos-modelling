/**/
#include <iostream.h> /* remove this */
#include <stdlib.h> /* includes exit(int) */

/* NSH, 1998 */
/* An client/server example for my Graduation Works */
/* derived from ser_cli.c edition 980611 */

#include "event.h"


/*                                 client/server                                   */

class server;
class client;

class requestdata
{
	public:
	server *s;
	client *c;
	double x;
};

class answerdata
{
	public:
	client *c;
	server *s;
	double sinx;
};

class server
{
	public:
	long int counter;
	eventarray * eap;
	server(eventarray * eap1);
	void procrequest(void * data);
};

class client
{
	public:
	double x;
	double sinx;
	enum {OK,NOK} ok;
	eventarray * eap;

	client(eventarray * eap1);
	void keyx(void);
	void printsinx(void);
	void sendrequest(server *s);
	void receiveanswer(void * data);
};
	
server::server(eventarray * eap1)
{
	eap = eap1;
	counter=0L;
};

void server::procrequest(void * data)
{
/* this one should process the request and send back the result */
	class epserver:public eventproc
	{
		public:
		answerdata ad;
		void onhappen(void)
		{
			(ad.c)->receiveanswer( (void *) &(this->ad) );
		};
	};
	requestdata * rd;
	static epserver eps;

	rd = (requestdata *) data;
	eps.ad.s=rd->s;
	eps.ad.c=rd->c;
	eps.ad.sinx=sin(rd->x);
		
	eap->chain(eap->now()+0.1,NULL,&eps);
};


client::client(eventarray * eap1)
{
	eap = eap1;
	x=0.0;
	sinx=0.0;
	ok=NOK;
};

void client::keyx(void)
{
	ok = NOK;
	cout<<"\nclient: Enter x : ";
	cin>>x;
	cout<<"\n; status set to NOK\n";
};

void client::printsinx(void)
{
	if (ok==OK)
		cout<<"sin("<<x<<")="<<sinx<<"\n";
	else
		cout<<"printsinx: ok!=OK\n";
};

void client::sendrequest(server *sp)
{
	class epclient:public eventproc
	{
		public:
		requestdata rd;
		void onhappen(void)
		{
			(rd.s)->procrequest( (void *) &(this->rd) );
		};
	};
	static epclient epc;	
	epc.rd.c=this;
	epc.rd.s=sp;
	epc.rd.x=x;
	eap->chain(eap->now()+0.1,NULL,&epc);
};

void client::receiveanswer(void * data)
{
	answerdata * ad;
	ad = (answerdata *) data;
	sinx=ad->sinx;
	ok = OK;
};


main() 
{
	eventarray ea(10);
	eventarray * eap=&ea;
	client c(eap);
	server s(eap);

	c.keyx();
	c.printsinx();
	eap->printenga();
	c.sendrequest(&s);
	c.printsinx();
	eap->printenga();
	eap->happen();
	c.printsinx();
	eap->printenga();
	eap->happen();
	c.printsinx();
	eap->printenga();

};

