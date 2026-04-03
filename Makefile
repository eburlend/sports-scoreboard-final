CC = gcc
CFLAGS = -std=c99 -D_DEFAULT_SOURCE -Wall -Wextra -Iinclude

TARGET = sports-scoreboard

SRC = \
src/app.c \
src/io.c \
src/main.c \
src/scoreboard.c \
src/stubs.c \
src/timebase.c \
src/fpga.c

OBJ = $(SRC:src/%.c=build/%.o)

all: $(TARGET)

build:
	mkdir -p build

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

clean:
	rm -rf build $(TARGET)