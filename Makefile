CC = cc
CFLAGS = -Wall -Wextra -std=gnu11
TARGET = sed_simplified
SOURCES = main.c operations.c
OBJECTS = $(SOURCES:.c=.o)

.PHONY: all clean test

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

%.o: %.c operations.h
	$(CC) $(CFLAGS) -c $< -o $@

test: $(TARGET)
	sh tests.sh ./$(TARGET)

clean:
	rm -f $(OBJECTS) $(TARGET)
