CC = gcc
CFLAGS = -Wall -Wextra -g
CPPFLAGS = -Iinclude

EXEC = CrashTech

SRC = $(wildcard src/*.c)
OBJ = $(patsubst src/%.c, build/%.o, $(SRC))
DEP = $(OBJ:.o=.d)

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^

build/%.o: src/%.c | build
	$(CC) $(CPPFLAGS) $(CFLAGS) -MMD -MP -c $< -o $@

build:
	mkdir -p build

-include $(DEP)

clean:
	rm -rf build $(EXEC)

re: clean all

.PHONY: all clean re