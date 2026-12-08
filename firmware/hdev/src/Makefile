# 93
# Makefile — HDEV house device layer (strike 2: the device set).
#
# Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
# (Greek, -ARR, All Rights Reserved, Without Prejudice)
# Anno V:xii e.n. — Method of Science, Aim of Religion.
#
# MECHANISM: two builds of the same source —
#   native  (the chamber's x86_64) runs the batteries;
#   arm64   (aarch64-linux-gnu cross) produces the artifacts
#           that bloom out. The source does not change between
#           them; that sameness is the cross-platform claim,
#           compiled — the HVK pattern of strike 1.
# DOCTRINE: `make test` is the gate. Nothing blooms out that
#   the batteries have not passed in-chamber.

CC       ?= cc
CROSS_CC ?= aarch64-linux-gnu-gcc
CFLAGS   ?= -std=c11 -Wall -Wextra -O2
CPPFLAGS += -Iinclude -Itests

SRC := src/hdev_bus.c src/hdev_touch.c src/hdev_touch_ili.c \
       src/hdev_panel.c src/hdev_nfc.c src/hdev_audio.c \
       src/hdev_shub.c src/hdev_camera.c src/hdev_fingerprint.c \
       src/hdev_power.c src/hdev_modem.c

MOCK := tests/hdev_mock.c

.PHONY: all native arm64 test clean
all: native arm64

build:
	mkdir -p build build-arm64

native: build
	$(CC) $(CFLAGS) $(CPPFLAGS) -fPIC -shared -o build/libhdev.so $(SRC)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o build/test_touch tests/test_touch.c src/hdev_touch.c src/hdev_bus.c $(MOCK)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o build/test_nfc tests/test_nfc.c src/hdev_nfc.c src/hdev_bus.c $(MOCK)
	$(CC) $(CFLAGS) $(CPPFLAGS) -o build/test_seats tests/test_seats.c $(SRC) $(MOCK)

arm64: build
	$(CROSS_CC) $(CFLAGS) $(CPPFLAGS) -fPIC -shared -o build-arm64/libhdev.so $(SRC)

test: native
	./build/test_touch
	./build/test_nfc
	./build/test_seats

clean:
	rm -rf build build-arm64

# 93 — Live, Love, and let Love, Live.
