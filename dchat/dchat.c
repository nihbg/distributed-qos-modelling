// 98.08.12, NSH
// a profile of the chat service. the profile will be used to make the
// distributed model

/**/

#include <stdlib.h>
#include <iostream.h>
#include "../EVENT/event.h"
#include "dobj.h"
#include "request.h"
#include "dcommline.h"

#define pricetype double


// exceptions
enum chatexcept 
{
	no_except,
	noroomsavailable,
	useralreadyin,
	nomoreusersallowed,
	useralreadyinroom,
	nosuchuser,
	nosuchroom,
	chat_other
};

enum roomtypeT
{
	small,
	medium,
	large
};

// chat service

/***************/
class partyT;
class roomT;
class consoleT;
class retailerT;
class chatserviceT;
class billhistoryT;
class messagehistoryT;
class subscriberT;

class roomT
{
	private:
	friend class chatserviceT;
	friend class partyT;
	partyT **users;
		// an array with pointers to the users of the room
		// no user is zero-pointer user
	void adduser(partyT *user) throw (chatexcept);
		// adds a user to the array of users of the room
		// throws exception if the pointer already exists
		// or if max number of users is to be exceeded
	void deleteuser(partyT *user) throw (chatexcept);
		// deletes a user from the array with users
		// by assigning a null pointer to its seed
		// throws an exception if user does not exist
	roomT(char * roomtopic, partyT *superuser, retailerT *retailer,
		int MaxNUsers_, roomtypeT roomtype_) throw (chatexcept);
		// constructor; creates a new room with the properties passed
		// as parameters
		// throws an exception on not-succeeded
	char * topic;
		// topic of the room
		// rooms are distinguished by the pointer (address), not the topic
	int MaxNUsers;
		// maximum number of users in the room. includes the superuser.
		// no sense to be 0
	int NUsers;
		// actual current number of users in the room. includes the superuser
		// a problem t obe solved is if the superuser can be not present
	void sendmessage(partyT *senderparty, partyT *receiverparty, char *message)
		throw (chatexcept);
		// sends a message to a receiver party
		// if receiver party = NULl then sends message to all parties in the room
		// throws an exception on communication error
	void sendmessagehistory(partyT *party) throw (chatexcept);
		// sends message history to the console of the party
		// throws an exception on communication error
	messagehistoryT *messagehistory;
		// message history to be sent on demand
	partyT * superuser;
	retailerT * retailer;
	roomtypeT roomtype;
}; // roomT

class retailerT
{
public:
partyT *party;
retailerT(partyT * party_);
};

retailerT::retailerT(class partyT * party_)
{
	party=party_;
};

/***************/



enum consoleexcept {no_excp, responsetimeout};

class consoleT
{
	public:
	char * getstring(void) throw (consoleexcept);
	void displaystring(char *string) throw (consoleexcept);
	char * getchar(void) throw (consoleexcept);
	void displaychar(char *string) throw (consoleexcept);
	consoleT(void);
};

consoleT::consoleT(void)
{
};

char * consoleT::getstring(void) throw (consoleexcept)
{
};

void consoleT::displaystring(char *string) throw (consoleexcept)
{
};

char * consoleT::getchar(void) throw (consoleexcept)
{
};

void consoleT::displaychar(char *string) throw (consoleexcept)
{
};

class partyT
{
// a class of any of the parties in the chat service
	public:
	consoleT console;
	void receivemessage( roomT *room, partyT *senderparty, char * message);
	// if room==NULL then the message comes form the retailer
	void sendmessage( roomT *room, partyT *receiver, char * message);
}; 

void partyT::receivemessage( roomT *room, partyT *senderparty, char * message)
{
	console.displaystring(message);
};

void partyT::sendmessage( roomT *room, partyT *receiver, char * message)
{
	message=console.getstring();
	room->sendmessage(this,NULL,message);
};

class billhistoryT
{
	// type on an entry used for invoice to the subscriber
	public:
	timetype starttime;
	timetype endtime;
	roomtypeT roomtype;
	pricetype priceperunittime;
	billhistoryT *next;
};	

class messagehistoryT
{
	char * message;
	messagehistoryT *next;
	messagehistoryT();
	~messagehistoryT();
};

messagehistoryT::~messagehistoryT
{
	next=NULL;
};

messagehistoryT::messagehistoryT
{
	next=NULL;
};

class subscriberT
{
	private:
	friend class chatserviceT;
	// service can change subscriber properties
	partyT *party;
	// the identifier of the party
	billhistoryT *bills;
	// the bill history of the subscriber;
};



void roomT::adduser(partyT *user) throw (chatexcept)
{
	int i,b;
	chatexcept e;
	for(i=0; i<=MaxNUsers; i++)
		if(users[i]==user) throw e=useralreadyinroom;
	for(i=(user==superuser?0:1),b=0; i<=MaxNUsers; i++)
		if(users[i]=NULL)
		{
			b=1;
			break;
		};
	if(b==0) throw e=nomoreusersallowed;
	users[i]=user;
};

void roomT::deleteuser(partyT *user) throw (chatexcept)
{
	int i,b;
	chatexcept e;
	for(i=0,b=0; i<=MaxNUsers; i++)
		if(users[i]==user)
		{
			b=1;
			break;
		};
	if (b==0) throw e=nosuchuser;
	users[i]=NULL;
};

roomT::roomT(char * roomtopic, partyT *superuser_, retailerT *retailer_,
	int MaxNUsers_, roomtypeT roomtype_) throw (chatexcept)
{
	topic = roomtopic;
	superuser = superuser_;
	retailer = retailer_;
	MaxNUsers = MaxNUsers_;
	users = new (partyT *) [MaxNUsers+1];
	for(int i=0; i++; i<=MaxNUsers) users[i]=NULL;
	NUsers=0;
	roomtype=roomtype_;
};


void roomT::sendmessage(partyT * senderparty, partyT *receiverparty,
	char *message)
	throw (chatexcept)
{
	int i,b;
	chatexcept e;
	if (receiverparty==NULL)
	{
		for (i=0; i<=MaxNUsers; i++)
			 if(users[i]!=NULL)
				users[i]->receivemessage(this,senderparty,message);
		return;
	};	
	for(i=0, b=0; i<=MaxNUsers; i++)
		if(users[i]==receiverparty)
		{
			b=1;
			break;
		};
	if (b==0) throw e=nosuchuser;
	receiverparty->receivemessage(this,senderparty,message);
};

void roomT::sendmessagehistory(partyT *party) throw (chatexcept)
{
};

class chatserviceT
{
	public:
		// in the beginning all the properties will be public
	roomT ** rooms;
		// and array with the rooms available
		// empty room pointer is a null pointer
	roomT * addroom(char * roomtopic, partyT *superuser,
		int MaxNUser, roomtypeT roomtype_) throw (chatexcept);
		// adds a room to the existing array of rooms
		// returns the pointer to the room. pointer is used as a unique
		// identifier (something like an address)
		//	throws exception for NRooms >= MaxNRooms
	void deleteroom(roomT *room_to_delete) throw(chatexcept);
		// deletes a room from the room * array
		// throws exception for a room with pointer not existing in the array
	chatserviceT(retailerT *retailer, int MaxNPart, int MaxNSubscribers)
		throw (chatexcept);
		// constructor
		// initialise the service. Adds properties as retailer (its address)
		// and the maximum number of rooms
		// throws an exception if failed to initialize the service
	~chatserviceT(void);
		// destructor
		// release the memory used by the service
	void stopservice();
		// stops the service
	void listrooms(partyT *requestor);
		// lists the rooms available on the console of the requestor
	subscriberT ** subscribers;
		// an array with pointers to subscribers
	int MaxNSubscribers;
	int NSubscribers;
	int MaxNRooms;
	int NRooms;
	void addsubscriber(subscriberT *subscriber) throw (chatexcept);
		//	adds a subscriber to the subscriber array
		// throws an exception if subscriber already exists or
		// if maximum number of subscribers is to be exceeded
	void deletesubscriber(subscriberT *subscriber) throw (chatexcept);
		// deletes a subscriber from the subscriber array
		// throws an exception if the party is not found to be a
		// subscriber
	retailerT *retailer;
		// the retailer of the service
	void sendretailermessage(partyT *sender, roomT *room, partyT *destination,
		char *message);
		// sends a retailer message to room. if room=NULL then message
		// is sent to all rooms
};

roomT * chatserviceT::addroom(char * roomtopic, partyT *superuser,
	int MaxNPart, roomtypeT roomtype_)
	throw (chatexcept)
{
	int i;
	int b;
	chatexcept excpt=noroomsavailable;
	for(i=1,b=0; i<=MaxNRooms; i++) if (rooms[i]==NULL) { b=1; break;};
	if (b==0) throw excpt;
	rooms[i] = new roomT(roomtopic,superuser,retailer,MaxNPart,roomtype_);
	return rooms[i];
};

void chatserviceT::deleteroom(roomT *room_to_delete) throw(chatexcept)
{
	int i,b;
	chatexcept e;
	for(i=1,b=0; i<=MaxNRooms; i++)
		if(rooms[i]==room_to_delete)
		{
			b=1;
			break;
		};
	if (b==0) throw e=nosuchroom;
	rooms[i]=NULL;
};

chatserviceT::chatserviceT(retailerT *retailer, int MaxNRooms,
	int MaxNSubscribers)
	throw (chatexcept)
{
	int i;
	this->retailer=retailer;
	this->MaxNRooms=MaxNRooms;
	this->NRooms=0;
	rooms=new roomT * [MaxNRooms+1];
	for(i=0; i<=MaxNRooms; i++) rooms[i]=NULL;
	this->MaxNSubscribers=MaxNSubscribers;
	this->NSubscribers=0;
	subscribers = new subscriberT * [MaxNSubscribers+1];
	for(i=0; i<=MaxNSubscribers; i++) subscribers[i]=NULL;
};

chatserviceT::~chatserviceT(void)
{
	delete [] rooms;
	delete [] subscribers;
};
void chatserviceT::stopservice()
{
};

void chatserviceT::listrooms(partyT *requestor)
{
};

void chatserviceT::addsubscriber(subscriberT *subscriber) throw (chatexcept)
{
};

void chatserviceT::deletesubscriber(subscriberT *subscriber) throw (chatexcept)
{
};


void chatserviceT::sendretailermessage(partyT *sender, roomT *room,
	partyT *destinationparty, char *message)
{
	int i;
	for(i=0; i<=NRooms; i++)
		if (rooms[i]!=NULL)
			rooms[i]->sendmessage(retailer->party,destinationparty,message);
};

/*******/
main()
{
	partyT party1,party2;
	retailerT retailer(&party1);
	chatserviceT *chatservice;

	chatservice= new chatserviceT(&retailer,3,10);
	
	delete chatservice;
};
/*******/

