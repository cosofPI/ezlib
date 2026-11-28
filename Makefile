CC = clang
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic
AR = ar
ARFLAGS = rcs

LIB = libezlib.a
OBJ = ezlib.o

all: $(LIB)

$(LIB): $(OBJ)
	$(AR) $(ARFLAGS) $@ $^

%.o: %.c ezlib.h
	$(CC) $(CFLAGS) -c $< -o $@

test: $(LIB) test.c
	$(CC) $(CFLAGS) test.c $(LIB) -o test
	./test

clean:
	rm -f $(OBJ) $(LIB) test a

.PHONY: all test clean
