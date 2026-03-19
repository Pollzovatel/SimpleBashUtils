CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -I.
TARGET = s21_grep
SRC = s21_grep.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET) *.o

rebuild: clean all

.PHONY: all clean rebuild
