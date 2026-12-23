CC      = gcc
CFLAGS  = -Wall -Wextra -std=gnu17 -g -Iinclude -pthread
SRC_DIR = src
BIN_DIR = bin
COMMON  = $(wildcard $(SRC_DIR)/common_*.c)
PROGS   = lotnisko logger kontroler generator samolot
all: $(addprefix $(BIN_DIR)/,$(PROGS))

$(BIN_DIR)/%: $(SRC_DIR)/%.c $(COMMON) | $(BIN_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(BIN_DIR):
	mkdir -p $(BIN_DIR)

clean:
	rm -rf $(BIN_DIR)

.PHONY: all clean
