// try example

// In PROG.C

void func(void) {
   // generate an exception
   RaiseException( /* specify your arguments */ );
}

// In CALLER.CPP
// How to test for C++ or C-based exceptions.
#include <std/exception.h>
#include <iostream.h>

int main(void) {
   try
   {            // test for C++ exceptions
      try
      {         // test for C-based structured exceptions
         func();
      }
      __except( shit )
      {
      cout << "A structured exception was generated.";

      /* specify actions to take for this structured exception */
      return -1;
      }
      return 0;
   };
   catch ( shit  )
   {
   // handler for any C++ exception
   cout << "A C++ exception was thrown.";
   return 1;
   }

}

