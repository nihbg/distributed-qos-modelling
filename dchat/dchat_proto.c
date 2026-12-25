
// prototypes of functions needed to immitate distributed environment
// NSH, 980821

// roomT::
	// server
	adduser_receiverequest
	adduser_sendanswer
	typedef struct {partyT *user;} adduser_indata
	typedef struct {void;} adduser_outdate

	deleteuser_receiverequest
	deleteuser_sendanswer
	typedef struct {partyT *user;} deleteuser_indata
	typedef struct {void;} deleteuser_outdata
	
	roomT_receiverequest // this should be out of roomT
	roomT_sendanswer		//
	typedef struct {char * roomtopic; partyT *superuser; retailerT *retailer;
      int MaxNUsers_; roomtypeT roomtype_;} roomT_indata
	typedef struct {roomT *room;} roomT_outdata

	sendmessage_receiverequest
	sendmaeesge_sendanswer
	typedef struct {partyT *senderparty; partyT *receiverparty; char *message;}
		sendmessage_indata
	typedef struct {void;} sendmessage_outdata 

	sendmessagehistory_receiverequest
	sendmessagehistory_sendanswer
	typedef struct sendmesagehistory_indata
	typedef struct sendmessagehistory_outdata

	// client
	partyT_receivemessage_sendrequest
	partyT_receivemessage_getanswer

// consoleT
	//server
	getstring_receiverequest
	getstring_sendanswer
	typedef struct getstring_indata
	typedef struct getstring_outdata

	displaystring_receiverequest
	displaystring_sendanswer
	typedef struct displaystring_indata
	typedef struct displaystring_outdata

// partyT
	//server	
	reveivemessage_receiverequest
	receivemessage_sendanswer
	typedef struct receivemessage_indata
	typedef struct receivemessage_outdata

	//client
	roomT_adduser_sendrequest
	roomT_adduser_receiveanswer

	roomT_deleteuser_sendrequest
	roomT_deleteuser_receiveanswer
	 
	roomT_sendmessage_sendrequest
	roomT_sendmessage_receiveanswer

	roomT_sendmessagehistory_sendrequest
	roomT_sendmessagehistory_receiveanswer

	chatserviceT_listrooms_sendrequest
	chatserviceT_listrooms_receiveanswer
	
// chatserviceT
	// server
	addroom_receiverequest
	addroom_sendanswer
	typedef struct addroom_indata
	typedef struct addroom_outdata

	deleteroom_receiverequest
	deleteroom_sendanswer
	typedef struct deleteroom_indata
	typedef struct deleteroom_outdata

	chatserviceT_receiverequest 	// this should be outa chatserviceT
	charserviceT_sendanswer			//
	typedef struct chatservice_indata
	typedef struct chatservice_outdata

	listrooms_receiverequest
	listrooms_sendanswer
	typedef struct listrooms_indata
	typedef struct listrooms_outdata

	addsubscriber_receiverequest
	addsubscriber_sendanswer
	typedef struct addsubscriber_indata
	typedef struct addsubscriber_outdata

	deletesubscriber_receiverequest
	deletesubscriber_sendanswer
	typedef struct deletesubscriber_indata
	typedef struct deletesubscriber_outdata

	sendretailermessage_receiverequest
	sendretailermessage_sendanswer
	typedef struct sendretailermessage_indata;
	typedef struct sendretailermessage_outdata;

	// client
	roomT_roomT_sendrequest
	roomT_roomT_receiveanswer

// retailerT
	// client
 	chatserviceT_addroom_sendrequest
	chatserviceT_addroom_receiveanswer

	chatserviceT_deleteroom_sendrequest
	chatserviceT_deleteroom_receiveanswer

	chatserviceT_chatservice_sendrequest
	chatserviceT_chatserviceT_receiveanswer

 	chatserviceT_addsubscriber_sendrequest
	chatserviceT_addsubscriber_receiveanswer

	chatserviceT_deletesubscriber_sendrequest
	chatserviceT_deletesubscriber_receiveanswer

	chatserviceT_sendretailermessage_sendrequest
	chatserviceT_sendretailermessage_receiveanswer

