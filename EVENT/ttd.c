#include <stdlib.h>
#include <math.h>

#define ENGA 0
#define FREE 1

#define Nevents 500

FILE *f;

struct eventT {double t; int next; int prev; };

struct eventT events[Nevents+2];

double t=0.0; /* absolute time */

void PrintEvent ( int i)
{
	printf("\nevents[%d]={t=%e,next=%d,prev=%d}",i,events[i].t,
		events[i].next,events[i].prev);
	if (i==ENGA) printf("*** ENGA ***");
	if (i==FREE) printf("*** FREE ***");
	};

void PrintEvents () {
	int i;
	for (i=0; i<(Nevents+2); i++) PrintEvent(i);
	};

void InitEvents ( struct eventT e[Nevents+2], int n)
	{
	int i,j;
	for (i=0, j=-1; i<(n+2); i++) {
		if (i==ENGA) {
			e[i].t=0;
			e[i].next=ENGA;
			e[i].prev=ENGA;
			continue;
			};
		if (i==FREE) {
			e[i].t=0;
			continue;
			};
		if(j==-1) {
			e[FREE].next=i;
			e[i].prev=FREE;
			e[i].t=0;
			j=i;
			continue;
			};
		e[i].t=0;
		e[i].prev=j;
		e[j].next=i;
		j=i;
		};
	e[j].next=FREE;
	e[FREE].prev=j;
	e[FREE].t=0;
	t=0.0;
	}; /* end of InitEvents */

int ChainEvent  ( double et)
{
	int i,free;
	if (et<t) {
		printf("\n ERROR: chaining old event\n");
		exit(1);
		};
	if (events[FREE].next==FREE) {
		printf("\n Error: no free event(s) to chain\n");
		exit(2);
		};
	for (i=events[ENGA].prev; i!=ENGA; i=events[i].prev) {
		if (et>=events[i].t) break;
		};
	free = events[FREE].next;
	events[FREE].next=events[events[FREE].next].next;
	events[events[FREE].next].prev=FREE;
	events[free].next=events[i].next;
	events[free].prev=i;
	events[free].t=et;
	events[events[free].prev].next=free;
	events[events[free].next].prev=free;
	events[ENGA].t=events[events[ENGA].next].t;
	return free;
	}; /* end ChainEvent () */

int RemoveEvent (int i)
	{
	if ((i==ENGA)||(i==FREE)) {
		printf("\n ERROR: cannot remove event[ENGA]||event[FREE]\n");
		exit(3);
		};
	events[events[i].prev].next=events[i].next;
	events[events[i].next].prev=events[i].prev;
	events[events[FREE].prev].next=i;
	events[i].prev=events[FREE].prev;
	events[i].next=FREE;
	events[FREE].prev=i;
	events[ENGA].t=events[events[ENGA].next].t;
	return i;
	}; /* RemoveEvent */

int HappenEvent () {
	if (events[ENGA].next==ENGA) {
		printf("\nERROR: no events to happen\n");
		exit(4);
		};
	if(t>events[ENGA].t) {
		printf("\n error: event to happen is older than abs.time\n");
		exit(5);
		};

	t=events[events[ENGA].next].t;
	return RemoveEvent(events[ENGA].next);
	}; /* end HappenEvent () */

int EditEvent ( int i, double et)
	{
	RemoveEvent(i);
	events[ENGA].t=events[events[ENGA].next].t;
	return ChainEvent(et);
	};

double Texp( double lambda, double p)
{
	return -log(1-p)/lambda;
	};


	int NextCall = FREE, h;
  	double Nsourc=20.0;
	double mjou=1; double alpha;
	int Nserv=1;
	int Nengserv=0 , Nengsourc = 0;
	long int NCalls=0, NServedCalls=(long int) 0.0, NAbortedCalls=0;
	double TCalls=0.0, TServedCalls=0.0, TAbortedCalls=0.0, TLosses=0.0;
	long int NTLosses=0;
	double tCall, TtoCall, tServe, TtoServe, tOld;
	double z=0.98, M=3.5, T=1;
//	double lambdaav=10;
	int prallow=0;
	/* some global variables */


#define NStuN 34
double StuN[]={  1, 2, 3, 4, 5, 6, 7, 8, 9,10,11,12,13,14,15,
                16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,
                40,60,120,10000.0};

#define NStuS 3
double StuS[]={0.9,0.95,0.98};

   
double Stu[NStuS][NStuN]=
	{
              {     6.31, 2.92, 2.35, 2.13, 2.02,1.943,1.895,
                    1.850,1.833,1.812,1.796,1.782,1.771,1.761,
                    1.753,1.746,1.740,1.734,1.729,1.725,1.721,
                    1.717,1.714,1.711,1.708,1.706,1.703,1.701,
                    1.699,1.697,1.681,1.671,1.658,1.645},

               {    12.71,4.30,3.18,2.77,2.57,2.45,2.36,2.31,
                     2.26,2.23,2.20,2.18,2.16,2.14,2.13,2.12,
                     2.11,2.10,2.09,2.09,2.08,2.07,2.07,2.06,
                     2.06,2.06,2.05,2.05,2.04,2.04,2.02,2.00,
                     1.980,1.960},

               {     31.8,6.96,4.54,3.75,3.36,3.14,3.00,2.90,2.82,
                     2.76,2.72,2.68,2.65,2.62,2.60,2.58,2.75,2.55,
                     2.54,2.53,2.52,2.51,2.50,2.49,2.48,2.48,2.47,
                     2.47,2.46,2.46,2.42,2.39,2.36,2.33},
   };
   
                    
double StudentCoeff( int N, double S)
   {
   int i,j,b;
   double Res=10000;
   for(i=0,b=0; i<NStuS; i++) 
   	if (StuS[i]==S) { b=1; break;}; 			
   if (b==0) {	printf("\nCannot find StuS[i]=%e",S);
   				exit(1);
   				};
   for(j=0; j<(double)NStuN; j++) {
   	if (StuN[j]<=N) {
      	Res=Stu[i][j];
         }         
      else {
      	break;
         };
      };
   return Res;
   };
   
      	
   
typedef struct { 
	double sum;
	double sumsq;
   long int n;
	double d;
	double av;
	} statsT;

void EnterStats( statsT *a, double xi)
	{
	(*a).n+=1;
	(*a).sum+=xi;
	(*a).sumsq+=(xi*xi);
	(*a).av=(*a).sum/(*a).n;
	if ((*a).n>=2)
		(*a).d=sqrt((((*a).sumsq-2*(*a).av*(*a).sum
      		  +(*a).n*(*a).av*(*a).av) /
      			((*a).n-1)/((*a).n)))*StudentCoeff((*a).n,0.95);
   else (*a).d=(*a).av*(*a).av;
	};

void PrintStats( char *s, statsT *a)
	{
	printf("\n\n%s",s);
	printf("\n n = %d",(*a).n);
	printf("\n av = %e",(*a).av);
	printf("\n d = %e",(*a).d);
	};

void InitStats ( statsT *a)
	{
	(*a).n=0;
	(*a).sum=0;
	(*a).sumsq=0;
	(*a).av=0;
	(*a).d=0;
	};

     
