#include "ezlib.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

void print_Bstring(Bstring s){
    for (size_t i = 0; i < s.len; i++){
        putchar(s.data[i]);
    }
}

Bstring C_to_Bstring(char *s){
    return (Bstring){
        .data = s,
        .len = strlen(s)
    };
}

int Bstring_cmp(Bstring a, Bstring b){
    if (a.len != b.len) return 0;
    for (size_t i = 0; i < a.len; i++){
        if (a.data[i] != b.data[i]) return 0;
    }
    return 1;
}

int Bstring_starter_char(Bstring s, Bstring prefix){
    if (prefix.len >= s.len) return 0;
    for (size_t i = 0; i < prefix.len; i++){
        if (prefix.data[i] != s.data[i]) return 0;
    }
    return 1;
}

Bstring Bstring_take(Bstring s, size_t n){
    if (n > s.len) n = s.len;
    return (Bstring) {
        .data = s.data,
        .len = n
    };
}

Bstring Bstring_drop(Bstring s, size_t n){
    if (n > s.len) n = s.len;
    return (Bstring) {
        .data = s.data + n,
        .len = s.len - n
    };
}

Bstring Bstring_trim(Bstring s, char b){
    while (s.len > 0 && s.data[0] == b){
        s = Bstring_drop(s, 1);
    }
    while (s.len > 0 && s.data[s.len - 1] == b){
        s = Bstring_take(s, s.len - 1);
    }
    return s;
}

int main(void){
    char *Cstring = " nice to make this happen ";

    Bstring slice = C_to_Bstring(Cstring);

    Bstring t_slice = Bstring_trim(slice, ' ');
    print_Bstring(t_slice);
    putchar('\n');

    Bstring b = Bstring_take(t_slice, 4);
    print_Bstring(b);
    putchar('\n');
}
