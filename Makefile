CC = clang
CFLAGS = -Wall -Wextra -Wpedantic -std=c23 -lraylib -o $(BIN) -g -Iinclude
SRC = src/main.c src/collision.c src/render.c
BIN = cats

.PHONY: all build clean
all: build

build:
	$(CC) $(CFLAGS) $(SRC)

clean:
	rm $(BIN)
