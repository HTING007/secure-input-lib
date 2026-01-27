CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -O2
INCLUDES:= -Isrc

DEMO    := demo.exe
TEST    := test_safeio.exe

.PHONY: all demo test clean

all: demo

demo: src/safeio.c src/safeio.h examples/demo.c
	$(CC) $(CFLAGS) $(INCLUDES) src/safeio.c examples/demo.c -o $(DEMO)

test: src/safeio.c src/safeio.h tests/test_safeio.c
	$(CC) $(CFLAGS) $(INCLUDES) src/safeio.c tests/test_safeio.c -o $(TEST)
	./$(TEST)

clean:
	rm -f $(DEMO) $(TEST) *.o
