
// 980823 NSH
// 
// type & class definitions etc

// remove next
typedef void partyT;
typedef void roomT;
typedef void messageT;
// uncomment next
// #include ...

enum kindofsignal
{
	messagetouser,
	messagetoroom,
	retailermessage,
	requestforuserlist,
	requestforroomlist,
	requestsformessagehistory,
	receivemessage,
	ready,
	delayed,
	discarded,
	malfunction,
	other
};

class messagetouserD //ata
{
	partyT *sender;
	roomT *rcvroom;
	partyT *rcvparty;
	messageT *message;
};

class messagetoroomD
{
	partyT *sender;
	roomT *rcvroom;
	messageT *message;
};

// retailermessage
class requestforuserlistD
{
	partyT *sender;
	roomT *room;
};


class requestforroomlistD
{
	partyT *sender;
};

class requestsformessagehistoryD
{
	partyT *sender;
	roomT *room;
};

class receivemessageD
{
	partyT *sender;
	messageT *message;
	roomT *sndroom;
};


class readyD
{
};

class delayedD
{
};

class discardedD
{
};

class malfunctionD
{
};

class otherD
{
};

class signalT
{
	kindofsignal signal;
	void *signalD;
};


// comment next when ready
main(){};
