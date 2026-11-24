#ifndef EZLIB
#define EZLIB

#include <stddef.h>

typedef struct {
    char *data;
    size_t len;
} Bstring;

void print_Bstring(Bstring s);

Bstring C_to_Bstring(char *s);

int Bstring_cmp(Bstring a, Bstring b);

int Bstring_starter_char(Bstring s, Bstring prefix);

Bstring Bstring_take(Bstring s, size_t n);
Bstring Bstring_drop(Bstring s, size_t n);

Bstring Bstring_trim(Bstring s, char b); // b as in byte (i coudlnt think of anything else)

#endif // !EXLIB
