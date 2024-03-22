CC := gcc
CFLAGS := -Wall

SRCDIR := src
BUILDDIR := bin

.PHONY: build clean run

# Source files (including subdirectories)
SOURCES := $(wildcard $(SRCDIR)/*.c) $(wildcard $(SRCDIR)/**/*.c)

# Create build directory and subdirectories if they don't exist
$(shell mkdir -p $(BUILDDIR))

# Main target
myshell: $(SOURCES)
	$(CC) $(CFLAGS) $^ -o $(BUILDDIR)/$@

build: $(SOURCES)
	$(CC) $(CFLAGS) $^ -03 -o $(BUILDDIR)/$@

run:
	make && $(BUILDDIR)/myshell

# Clean rule
clean:
	rm -rf $(BUILDDIR)
