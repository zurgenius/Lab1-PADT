CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I./include -I./tests
TARGET = lab1

SRCS = $(wildcard src/*.c tests/*.c)
OBJS = $(SRCS:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) -lm

src/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

tests/%.o: tests/%.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET) $(ARGS)

run-tests: $(TARGET)
	./$(TARGET) --tests

run-exp: $(TARGET)
	./$(TARGET) --exp

.PHONY: all clean run run-tests run-exp
