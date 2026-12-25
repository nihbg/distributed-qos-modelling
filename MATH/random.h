/* &k3G */
/* random.h */
/* by NSH, 1997.10.19 */
/* scribed here on 1997.10.20 */
// defines double rnd() [0..1)

#ifndef RANDOM_H
#define RANDOM_H

#include <stdio.h>
#include <limits.h>
#include <math.h>
#include <time.h>
#include <stdlib.h>

unsigned long int RND_pseudo_static_int=452462562;
unsigned long int RND1_pseudo_static_int=143464575;
unsigned long int RND2_pseudo_static_int=765436356;
unsigned long int RND_filter_max=0x10000000;

void rndmize() {
   unsigned long int r, r1, r2;
   // randomize();
   r=((unsigned long int)rand()+0x8000*(unsigned long int)rand())*2;
   r1=((unsigned long int)rand()+0x8000*(unsigned long int)rand())*2;
   r2=((unsigned long int)rand()+0x8000*(unsigned long int)rand())*2;
   /* printf("\n%ld, %ld, %ld",r,r1,r2); */
   RND_pseudo_static_int=r;
   RND1_pseudo_static_int=r1;
   RND2_pseudo_static_int=r2;
   };


double rnd1() {
	static unsigned long int a=104805, m=1048576, c=221591;
	/* uses RND1_pseudo_static_int */
	if (RND1_pseudo_static_int==0) {
		printf("\n RND1_pseudo_static_int = 0");
		exit(1);
		};

	RND1_pseudo_static_int=a*RND1_pseudo_static_int +
	  m*(RND1_pseudo_static_int%c);
	return ( (double) (RND1_pseudo_static_int % RND_filter_max)
		/ (double) RND_filter_max);
	};

double rnd2() {
	static unsigned long int a=6541, m=65536, c=13849;
	/* uses RND2_pseudo_static_int */
	if (RND2_pseudo_static_int==0) {
		printf("\n RND2_pseudo_static_int = 0");
		exit(1);
		};

	RND2_pseudo_static_int=a*RND2_pseudo_static_int +
	  m*(RND2_pseudo_static_int%c);
	return ( (double) (RND2_pseudo_static_int % RND_filter_max)
		/ (double) RND_filter_max);
	};


double rndstd()
{
	return (double)rand()/(double)RAND_MAX;
};

double rnd() {
	static unsigned long int a=103805, m=1083576, c=220533;
	/* uses RND_pseudo_static_int */
	if (RND_pseudo_static_int==0) {
		printf("\n RND_pseudo_static_int = 0");
		exit(1);
		};

	RND_pseudo_static_int=a*RND_pseudo_static_int +
	  m*(RND_pseudo_static_int%c);
	if ((RND_pseudo_static_int%1024)<511)
		return rnd1();
	else return rnd2();
	};

#endif
/* end of random.h */

