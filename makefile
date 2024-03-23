CC := gcc
CFLAGS := -Wall

.PHONY: build clean run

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
