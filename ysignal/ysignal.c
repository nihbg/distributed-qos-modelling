
#include "ysignal.h"

class signalT1:public virtual signalT
{
	public:
	enum signalkindT {request=0,answer};
};

main()
{
	signalT1 s;
	s.kind=s.request;
	s.kind=s.request;
};
