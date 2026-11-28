#include "ezlib.h"
#include <stdlib.h>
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

int arena_init(Arena *arena, size_t capacity){
    if (arena == NULL || capacity == 0) return 0;
    
    unsigned char *tmp = malloc(capacity);
    if (!tmp){
        arena->memory = NULL;
        arena->capacity = 0;
        arena->used = 0;
        return 0;
    }

    arena->memory = tmp;
    arena->capacity = capacity;
    arena->used = 0;
    
    return 1;
}

void *arena_alloc(Arena *arena, size_t size){
    if (!arena) return NULL;
    if (size == 0) return arena->memory;

    size_t align = _Alignof(max_align_t);
    size_t pad = (align - (arena->used % align)) % align;
    size_t avail = arena->capacity - arena->used;
    if (pad > avail || size > avail - pad) return NULL;

    arena->used += pad;
    void *result = arena->memory + arena->used;
    arena->used += size;
    return result;
}

int arena_reset(Arena *arena){
    if (!arena) return 0;
    arena->used = 0;
    return 1;
}

int arena_destroy(Arena *arena){
    if (!arena) return 0;
    free(arena->memory);
    arena->memory = NULL;
    arena->capacity = 0;
    arena->used = 0;

    return 1;
}
