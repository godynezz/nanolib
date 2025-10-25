CC = clang
CFLAGS = -std=c99 -pedantic -Wall -Werror -Wextra -g -Iinclude

TARGET = out/main

SRCS = src/main.c

all: $(TARGET)

run: $(TARGET)
	./$(TARGET)

$(TARGET): $(SRCS) include/lib.h
	mkdir -p out
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)

clean:
	rm -rf out
