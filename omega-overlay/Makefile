PREFIX ?= $(HOME)/.local
CFLAGS ?= -O2
CFLAGS += -Wall $(shell pkg-config --cflags x11 xft xrender xfixes)
LIBS = $(shell pkg-config --libs x11 xft xrender xfixes) -lm

omega-overlay: omega-overlay.c
	$(CC) $(CFLAGS) -o $@ $< $(LIBS)

install: omega-overlay
	install -Dm755 omega-overlay $(PREFIX)/bin/omega-overlay

clean:
	rm -f omega-overlay
.PHONY: install clean
