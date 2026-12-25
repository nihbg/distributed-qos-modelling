#include <stdio.h>
#include <iostream.h>
#include <std/exception.h>

typedef int my_ex_type;

int my_func1(int i) throw (long int,double,my_ex_type)
{
    	int me=1;
		double md;
		long int mi;

    try
    {
        if(i==1) throw me=1;
        if(i==2) throw me=2;
			if(i==3) throw md=3.0;
			if(i==4) throw md=4.0;
			if(i==5) throw mi=5;
    }
    catch ( my_ex_type E)
    {
        cout<<"my_ex_type "<<E<<"\n";
        throw;
    }
    catch ( double D )
    {
        cout<<"double type "<<D<<"\n";
        throw;
    }
	 catch ( ... )
	 {
		cout<<"other exception\n";
		throw;
	 };
    return i;
};

int main(int argc, char **argv)
{

   try 
	{
		cout<<"\nmy_func1="<<my_func1(1)<<"\n";
	}
   catch (int E)
   {
       cout<<"E="<<E<<"\n";
   }
	catch (double D)
	{
			cout<<"D="<<D<<"\n";
	}
	catch (long int I)
	{
			cout<<"I="<<I<<"\n";
	}
    getchar();
    return 0;
}
