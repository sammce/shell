# Name: Sam McElligott
# Student ID: 22493902
#
# I hereby declare that this is my own work, unless otherwise stated, in full accordance with DCU academic integrity policy.

CC := gcc
CFLAGS := -Wall

.PHONY: myshell build run clean

# Source files (including subdirectories)
SOURCES := $(wildcard ./*.c) $(wildcard ./**/*.c)

# Main target
myshell: $(SOURCES)
	$(CC) $(CFLAGS) $^ -o ./$@

build: $(SOURCES)
	$(CC) $(CFLAGS) $^ -03 -o ./$@

run:
	make && ./myshell

# Clean rule
clean:
	rm -rf myshell
