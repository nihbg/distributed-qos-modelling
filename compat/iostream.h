/* Compatibility shim for the pre-standard (1998) headers in this tree.
 *
 * The original code was written for a compiler that shipped <iostream.h>
 * with cout/cerr/ios in the global namespace.  Modern GCC/Clang have
 * removed that header.  Adding -Icompat to the include path makes every
 * existing "#include <iostream.h>" resolve to this file, which pulls in
 * the standard <iostream> and brings the names into the global namespace,
 * so the legacy sources need no other iostream-related edits.
 */
#ifndef COMPAT_IOSTREAM_H
#define COMPAT_IOSTREAM_H

#include <iostream>

using namespace std; /* cout, cerr, ios, ... in global namespace, as in 1998 */

#endif /* COMPAT_IOSTREAM_H */
