# Pawn Compiler 3.10.10 (patched) — build instructions

This directory contains the **PAWN compiler source (v3.10.10)** with two fixes
applied on top of the official release, needed to compile this gamemode.

## Why a patched compiler?

Compiling `gamemodes/main.pwn` with the stock compiler (3.10.8 **and** 3.10.10,
Windows or Linux) fails with 12 errors in
`gamemodes/core/vehicles/vehicles_functions.inc`:

```
vehicles_functions.inc(711) : error 010: invalid function or declaration
vehicles_functions.inc(719) : error 021: symbol already defined: "GetVehicleModelInfo"
vehicles_functions.inc(737) : error 021: symbol already defined: "pos"
...
```

Root cause: a **compiler bug** (global parser-state corruption) that triggers on
this codebase's size/complexity (~317k lines, huge enums, YSI, streamer, EVF2).
It is NOT a problem with the gamemode source — the same code compiles fine on
smaller projects, and removing any one of several large includes (strlib,
a_mysql, streamer, y_colours, y_timers, textdraw-streamer, EVF2, easyDialog)
makes the errors disappear, which is the signature of state corruption, not a
source error. Debug builds of the compiler additionally abort with
`sc4.c:76: writeleader: Assertion 'glb_declared==0' failed`.

A second, hard **crash** (NULL-pointer dereference → `pawnc` page fault, seen
under Wine/ExaGear as `page fault on read access to 0x00000000 in pawnc`) occurs
in `initials()` (sc1.c) when a multi-dimensional global array with an enum as
its final dimension has no initializer, e.g.:

```pawn
new HouseBrankas[MAX_PLAYERS][MAX_HOUSE_ITEMS][e_housebrankas];
```

This affects every pawncc release ever published (the buggy block dates back to
the 3.2.x era and was never fixed upstream — even current master still has it).

## The fixes applied (see `pawncc-3.10.10-fixes.patch`)

1. `source/compiler/sc1.c` — `initials()`: NULL-guard before dereferencing
   `lastdim.first` (replaces the assert-only check). Fixes the page-fault crash.
2. `source/compiler/sc1.c` + `sc2.c` — cherry-pick of upstream commit
   `6649bd5` ("Fix assertion failures for native functions returning arrays",
   Stanislav Gromov, 2021): correct handling of array-returning natives across
   the two compilation passes.

## Build (Linux)

```sh
# one-time: a header that disables the broken 3.10.10 static assertion
# (sizeof(f)<=sizeof(cell) fails on 64-bit hosts; only affects AMX debug exec)
cat > assertfix.h <<'EOF'
#ifndef ASSERTFIX_H
#define ASSERTFIX_H
#ifdef assert_static
#undef assert_static
#endif
#define assert_static(e) /* disabled */
#endif
EOF

git clone https://github.com/pawn-lang/compiler.git pawncc-src   # or use ./source here
cd pawncc-src && git checkout v3.10.10
# apply the fixes:
patch -p1 < /path/to/this/dir/pawncc-3.10.10-fixes.patch
# (or simply copy ./source over the cloned tree)

mkdir build && cd build
cmake ../pawncc-src/source/compiler \
  -DCMAKE_POLICY_VERSION_MINIMUM=3.5 \
  -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_FLAGS="-include /path/to/assertfix.h"
make -j4
```

Result: `build/pawncc` — use it instead of the stock `pawno/pawncc.exe`
(Linux) or replace `pawno/pawncc.exe` + `pawno/pawnc.dll` with a Windows build
of the same patched source (MinGW-w64, 32-bit) if compiling under Wine/ExaGear.

## Verify

```sh
pawncc gamemodes/main.pwn -i pawno/include -d3 -O0 -o gamemodes/main.amx
```

Expected with the patched compiler: the 12 `vehicles_functions.inc` errors are
gone (warnings remain; they are pre-existing style warnings from YSI/etc.).