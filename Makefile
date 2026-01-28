#***************************************************************
# File: Makefile
# Description:
#   Builds the 2048 terminal game project and unit tests.
# Notes:
#   - `make`       builds the game
#   - `make test`  builds the test binary
#   - `make run`   runs the game
#   - `make clean` removes binaries, objects, and save files
#***************************************************************

CC := gcc
CFLAGS := -std=c11 -O2 -Wall -Wextra -Wpedantic -Iinclude
LDFLAGS :=

BIN := 2048
TEST_BIN := test_2048

SAVE_FILES := save.dat highscore.dat

SRCS := $(wildcard src/*.c)
OBJS := $(SRCS:.c=.o)

TEST_SRCS := $(filter-out src/main.c, $(SRCS)) tests/test_2048.c
TEST_OBJS := $(TEST_SRCS:.c=.o)

.PHONY: all clean run test

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

test: $(TEST_BIN)

$(TEST_BIN): $(TEST_OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

tests/%.o: tests/%.c
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(BIN)

clean:
	rm -f $(BIN) $(TEST_BIN) $(OBJS) $(TEST_OBJS) $(SAVE_FILES)
