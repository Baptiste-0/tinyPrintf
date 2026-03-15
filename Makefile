CC=gcc
CFLAGS=-std=c99 -Werror -Wall -Wextra -Wvla -pedantic
LDFLAGS=
LDLIBS=-lcriterion
SRCS=src/tinyprintf.c
OBJS=$(SRCS:.c=.o)
TESTS=tests/test.c
OBJS2=$(TESTS:.c=.o)

all: src/tinyprintf.o
	$(CC) -c -o $^ $(LDFLAGS) $(LDLIBS)


check: testsuite
	./testsuite

testsuite: $(OBJS) ${TESTS}
	$(CC) -o $@ $^ $(LDFLAGS) $(LDLIBS)

clean:
	$(RM) $(OBJS) testsuite
