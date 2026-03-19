CC = gcc
CFLAGS = -Wall -Wextra -Werror -pedantic -std=c11 -I.
TARGET = s21_cat
SRCS = s21_cat.c
OBJS = $(SRCS:.c=.o)

.PHONY: all clean

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c s21_cat.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
