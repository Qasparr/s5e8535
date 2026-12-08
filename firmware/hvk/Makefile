# 93
# Makefile — HVK house driver layer (Plate II stack).
#
# Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
# (Greek, -ARR, All Rights Reserved, Without Prejudice)
# Anno V:xii e.n. — Method of Science, Aim of Religion.
#
# MECHANISM: two builds of the same source —
#   native  (the chamber's x86_64) runs the batteries;
#   arm64   (aarch64-linux-gnu cross) produces the artifacts that
#           bloom out. The source does not change between them;
#           that sameness is the cross-platform claim, compiled.
# DOCTRINE: `make test` is the gate. Nothing blooms out that the
#   battery has not passed in-chamber.

CC       ?= cc
CROSS_CC ?= aarch64-linux-gnu-gcc
CFLAGS   ?= -std=c11 -Wall -Wextra -O2
CPPFLAGS += -Iinclude

SRC := src/hvk_core.c src/hal_telemetry_filter.c \
       src/shim_gralloc.c src/shim_drm.c

.PHONY: all native arm64 test clean
all: native arm64

build:
	mkdir -p build build-arm64

native: build
	$(CC) $(CFLAGS) $(CPPFLAGS) -fPIC -shared -o build/libhvk.so $(SRC)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o build/test_filter tests/test_filter.c src/hal_telemetry_filter.c
	$(CC) $(CFLAGS) $(CPPFLAGS) -o build/test_core tests/test_core.c $(SRC)

arm64: build
	$(CROSS_CC) $(CFLAGS) $(CPPFLAGS) -fPIC -shared -o build-arm64/libhvk.so $(SRC)

test: native
	./build/test_filter
	./build/test_core

clean:
	rm -rf build build-arm64

# 93 — Live, Love, and let Love, Live.
