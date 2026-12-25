
// ysignal.h
// yet another signal header file :)
// NSH, 19980828

#ifndef YSIGNAL_H
#define YSIGNAL_H

class signalT
{
	public:
	enum signalkindT {zero=0};
	signalkindT kind;
	void *data;	
};

template <class signalT> class signalhandlerT
{
	public:
	virtual void sendsignal<signalT>(signalT *s);
	virtual void acceptsignal<signalT>(signalT *s);
};

template <class signalT> void signalhandlerT<signalT>::sindsignal(signalT *s)
{
};

template <class signalT> void signalhandlerT<signalT>::acceptsignal(signalT *s)
{
};
	
#endif
