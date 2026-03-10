CC = cc
CFLAGS = -std=c89 -Wall -Wextra -Wpedantic -O2
LDFLAGS =

BINARIES = get-age set-age
COMMON_OBJ = common.o

.PHONY: all clean

all: $(BINARIES)

get-age: get-age.o $(COMMON_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

set-age: set-age.o $(COMMON_OBJ)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

get-age.o: get-age.c common.h
set-age.o: set-age.c common.h set-age.h
common.o: common.c common.h

clean:
	rm -f *.o $(BINARIES)
