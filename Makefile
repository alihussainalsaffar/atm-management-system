CC ?= gcc
CSTD ?= -std=c11
WARN ?= -Wall -Wextra -Wpedantic
OPT ?= -O2

CFLAGS_COMMON := $(CSTD) $(WARN) $(OPT)

SRC := src/main.c src/auth.c src/system.c src/ui.c src/crypto.c
SQLITE_DIR := third_party/sqlite-amalgamation-3510200
SQLITE_AMALGAMATION := $(SQLITE_DIR)/sqlite3.c

OBJ_TEXT := $(patsubst src/%.c,build/text/%.o,$(SRC))
OBJ_SQLITE := $(patsubst src/%.c,build/sqlite/%.o,$(SRC)) build/sqlite/sqlite3.o

ifeq ($(OS),Windows_NT)
EXE := .exe
else
EXE :=
endif

BIN_TEXT := atm$(EXE)
BIN_SQLITE := atm-sqlite$(EXE)

.PHONY: all text sqlite run run-sqlite clean help

all: text

help:
	@echo "Targets:"
	@echo "  make text        - Build text-file backend binary ($(BIN_TEXT))"
	@echo "  make sqlite      - Build SQLite backend binary ($(BIN_SQLITE))"
	@echo "  make run         - Build and run text-file backend"
	@echo "  make run-sqlite  - Build and run SQLite backend"
	@echo "  make clean       - Remove binaries and build artifacts"

text: $(BIN_TEXT)

sqlite: $(BIN_SQLITE)

$(BIN_TEXT): $(OBJ_TEXT)
	$(CC) $(CFLAGS_COMMON) -o $@ $^

$(BIN_SQLITE): $(OBJ_SQLITE)
	$(CC) $(CFLAGS_COMMON) -o $@ $^

build/text/%.o: src/%.c src/header.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS_COMMON) -c $< -o $@

build/sqlite/%.o: src/%.c src/header.h $(SQLITE_DIR)/sqlite3.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS_COMMON) -DUSE_SQLITE -I$(SQLITE_DIR) -c $< -o $@

build/sqlite/sqlite3.o: $(SQLITE_AMALGAMATION) $(SQLITE_DIR)/sqlite3.h
	@mkdir -p $(@D)
	$(CC) $(CFLAGS_COMMON) -I$(SQLITE_DIR) -c $(SQLITE_AMALGAMATION) -o $@

run: text
	./$(BIN_TEXT)

run-sqlite: sqlite
	./$(BIN_SQLITE)

clean:
	@rm -rf build
	@rm -f $(BIN_TEXT) $(BIN_SQLITE)
