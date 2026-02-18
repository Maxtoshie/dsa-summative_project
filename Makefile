# Compiler and Flags
CC = gcc
CFLAGS = -Wall -Werror -Wextra -pedantic -std=gnu89

# Source files
SOURCES = event_log.c auth_tree.c social_graph.c route_opt.c huffman.c

# Executable names (stripping .c extension)
EXECUTABLES = $(SOURCES:.c=)

# Default target: compile all programs
all: $(EXECUTABLES)

# Rule to compile each source file into its own executable
%: %.c
	$(CC) $(CFLAGS) $< -o $@

# Target to check Betty coding style (requires betty-style and betty-doc installed)
check:
	betty $(SOURCES)

# Target to remove all executables
clean:
	rm -f $(EXECUTABLES)

# Target to recompile everything from scratch
re: clean all

.PHONY: all check clean re
