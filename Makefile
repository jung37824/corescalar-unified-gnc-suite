# CoreScalar Unified GNC Suite v1.1.1 — Public Integration Quickstart Makefile
# Copyright (c) CoreScalar. All Rights Reserved. Patent Pending.
# Requires licensed binary libraries placed in ./lib (not distributed in this public repository).

CC       ?= cc
CFLAGS   ?= -std=c99 -O3 -fno-fast-math -Wall -Wextra -Iinclude
LDFLAGS  ?= -Llib
LDLIBS   ?= -lcs_leo_pro -lcs_adcs_pro -lcs_oisl -lm
TARGET   := build/gnc_suite_quickstart

.PHONY: all clean

all: $(TARGET)

$(TARGET): examples/gnc_suite_quickstart.c
	@mkdir -p build
	$(CC) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

clean:
	rm -rf build
