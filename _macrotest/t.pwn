#include <a_samp>
#define Foo(%0,%1,%2,%3) Foo(%0,%1,2,3)
Foo(a,b,c) { return a+b+c; }
main(){ new x = Foo(1,2,3); printf("%d", x); }
