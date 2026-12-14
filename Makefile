CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -Werror -pedantic -O2
INCLUDES = -Iinclude

.PHONY: all test clean

all: test

test:
	$(CC) $(CFLAGS) $(INCLUDES) src/ringlog.c tests/test_ringlog.c -o test_ringlog
	./test_ringlog

clean:
	rm -f test_ringlog *.o
