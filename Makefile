CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude -Itests

SRC = src/my_malloc.c
TEST_SRC = tests/test_my_malloc.c
TEST_BIN = test_runner

.PHONY: all test clean

all: test

test: $(TEST_BIN)
	./$(TEST_BIN)

$(TEST_BIN): $(SRC) $(TEST_SRC)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(TEST_BIN) test-results.json *.o
