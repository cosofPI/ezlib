#ifndef EZLIB
#define EZLIB

#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

typedef struct {
    char *data;
    size_t len;
} Bstring;

void print_Bstring(Bstring s);

Bstring C_to_Bstring(char *s);

char *B_to_Cstring(Bstring s); // caller owns the c string, caller must free it

int Bstring_cmp(Bstring a, Bstring b);

int Bstring_starter_char(Bstring s, Bstring prefix);

Bstring Bstring_take(Bstring s, size_t n);
Bstring Bstring_drop(Bstring s, size_t n);

Bstring Bstring_trim(Bstring s, char b); // b as in byte (i coudlnt think of anything else)

 Bstring Bstring_insert(Bstring b, size_t i, const char *s);

typedef struct{
    unsigned char *memory;
    size_t capacity;
    size_t used;
} Arena;

int arena_init(Arena *arena, size_t capacity);

void *arena_alloc(Arena *arena, size_t size);

int arena_reset(Arena *arena);

int arena_destroy(Arena *arena);

#endif // !EXLIB
