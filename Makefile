CC := gcc
CFLAGS := -O2 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -std=c11
CPPFLAGS := -Iinclude
TARGET := library_management
SRC := src/main.c src/library.c
TEST_TARGET := library_tests
TEST_SRC := tests/test_library.c src/library.c

.PHONY: all test clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $^

$(TEST_TARGET): $(TEST_SRC)
	$(CC) $(CPPFLAGS) $(CFLAGS) -o $@ $^ -lm

test: $(TEST_TARGET)
	./$(TEST_TARGET)

clean:
	rm -f $(TARGET) $(TEST_TARGET) *.o
