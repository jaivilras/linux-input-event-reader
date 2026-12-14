CC      ?= gcc
CFLAGS  ?= -O2 -Wall -Wextra -std=c11
CFLAGS  += -Iinclude

TARGET = input_reader

.PHONY: all clean

all: $(TARGET)

$(TARGET): src/input_reader.c include/keymap.h
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f $(TARGET)
