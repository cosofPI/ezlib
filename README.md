# ezlib

Small C11 library for better functionalities like byte strings and arenas.

## Build

    make

This creates `libezlib.a`, a static library.

## Use the library

Build the library with `make`. Copy `libezlib.a` and `ezlib.h` into your project. Link with `-lezlib`:

    clang -std=c11 -Wall -Wextra main.c -I/path/to/ezlib -L/path/to/ezlib -lezlib -o app

Run `make clean` to remove build output.

## Files

- `ezlib.h` - public types and function declarations
- `ezlib.c` - implementation
- `Makefile` - builds the static library  

---
**NOTE:** `README` **and** `Makefile` **were made with AI**
