CC      = gcc
CFLAGS  = -O2 -Wall -Wextra
SRC     = gitsquash.c
PREFIX ?= $(HOME)
OUT     = $(DESTDIR)$(PREFIX)/bin/gitsquash

.PHONY: all install

all: $(OUT)

install: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) $< -o $@
