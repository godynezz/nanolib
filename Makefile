CC = clang
CFLAGS = -std=c99 -pedantic -Wall -Werror -Wextra -Iinclude
CDEBUG_COMPILE_FLAGS = -DNANO_DEBUG


LIBNAME = libnano.a
SRCS = src/bytes.c src/dinamicArray.c src/hashMap.c src/ioHelpers.c src/linkedList.c src/log.c src/strings.c
OBJS = $(SRCS:src/%.c=out/%.o)

TESTEXEC = out/main

all: $(LIBNAME)

$(LIBNAME): $(OBJS) 
	ar rcs $@ $^
	@echo "Built static library: $(LIBNAME)"

out/%.o: src/%.c include/nano.h
	@mkdir -p out
	$(CC) $(CFLAGS) -c -o $@ $<

test: $(TESTEXEC)
	./$(TESTEXEC)

$(TESTEXEC): src/test.c $(LIBNAME)
	@mkdir -p out
	$(CC) $(CFLAGS) $(CDEBUG_COMPILE_FLAGS) -o $@ src/test.c -L. -lnano

clean:
	rm -rf out $(LIBNAME)

format:
	clang-format -i $(SRCS) include/nano.h src/test.c


.PHONY: all test clean format