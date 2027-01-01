CC      = gcc
CFLAGS  = -O2 -Wall -Wextra
PREFIX ?= $(HOME)
BINDIR  = $(DESTDIR)$(PREFIX)/bin

SRCS    = $(wildcard *.c)
OUTS    = $(patsubst %.c,$(BINDIR)/%,$(SRCS))

.PHONY: all install

all: $(OUTS)

install: $(OUTS)

$(BINDIR)/%: %.c
	$(CC) $(CFLAGS) $< -o $@
