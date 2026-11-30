CC = gcc
CFLAGS = -Wall -O2
LIB = msglib
P = 5
N = 5
ARGS = -p $(P) -n $(N)

PROGRAM = start
PROGRAM2 = proc
PROGRAM3 = enc
PROGRAM4 = chan

all: src/$(PROGRAM).c src/$(PROGRAM2).c src/$(PROGRAM3).c src/$(LIB).c
	@$(CC) $(CFLAGS) -c src/$(LIB).c -o src/$(LIB).o
	@$(CC) $(CFLAGS) -c src/$(PROGRAM).c -o src/$(PROGRAM).o
	@$(CC) $(CFLAGS) -c src/$(PROGRAM2).c -o src/$(PROGRAM2).o
	@$(CC) $(CFLAGS) -c src/$(PROGRAM3).c -o src/$(PROGRAM3).o
	@$(CC) $(CFLAGS) -c src/$(PROGRAM4).c -o src/$(PROGRAM4).o
	@$(CC) $(CFLAGS) src/$(LIB).o src/$(PROGRAM).o -o bld/$(PROGRAM)
	@$(CC) $(CFLAGS) src/$(LIB).o src/$(PROGRAM2).o -o bld/$(PROGRAM2)
	@$(CC) $(CFLAGS) src/$(LIB).o src/$(PROGRAM3).o -o bld/$(PROGRAM3)
	@$(CC) $(CFLAGS) src/$(LIB).o src/$(PROGRAM4).o -o bld/$(PROGRAM4)

run: all bld/$(PROGRAM)
	./bld/$(PROGRAM) $(ARGS)

clean:
	@rm -f src/*.o bld/*
