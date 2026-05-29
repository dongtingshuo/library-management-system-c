CC := gcc
CFLAGS := -Wall -Wextra -std=c11
TARGET := library_management
SRC := src/library_management.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $@ $^

clean:
	rm -f $(TARGET) *.o
