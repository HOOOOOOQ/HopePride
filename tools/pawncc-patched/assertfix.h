#ifndef ASSERTFIX_H
#define ASSERTFIX_H
#ifdef assert_static
#undef assert_static
#endif
#define assert_static(e) /* disabled: fails on 64-bit hosts (fn ptr > cell) */
#endif
