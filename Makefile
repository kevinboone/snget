VERSION := 0.1a
CC      := gcc
EXTRA_CFLAGS ?= 
EXTRA_LDLAGS ?= 
CFLAGS  := -g -O3 -Wall -Wno-unused-result -Wno-deprecated-declarations $(EXTRA_CFLAGS)
LDFLAGS := $(EXTRA_LDFLAGS)
LIBS    := -lssl -lcrypto
DESTDIR :=
PREFIX  := /usr
BINDIR  := /sbin
MANDIR  := /share/man
DOCDIR  := /share/doc
APPNAME := snget
TARGET	:= $(APPNAME)
SOURCES := $(sort $(shell find src/ -type f -name *.c))
OBJECTS := $(patsubst src/%,build/%,$(SOURCES:.c=.o))
DEPS	:= $(OBJECTS:.o=.deps)

$(TARGET): $(OBJECTS)
	$(CC) -o $(TARGET) $(LDFLAGS) $(OBJECTS) $(LIBS)
	$(CC) -s -static -o binaries/$(TARGET).x64 $(LDFLAGS) $(OBJECTS) $(LIBS)

build/%.o: src/%.c
	@mkdir -p build/
	$(CC) $(CFLAGS) -DVERSION=\"$(VERSION)\" -DAPPNAME=\"$(APPNAME)\" -MD -MF $(@:.o=.deps) -c -o $@ $< 

clean:
	$(RM) -r build/ $(TARGET) 

docs:
	pandoc -f markdown -t plain README.md > doc/$(APPNAME).txt
	cp README.md doc/$(APPNAME).md

install:
	mkdir -p $(DESTDIR)/$(PREFIX)/$(DOCDIR)/$(APPNAME)/
	install -s -D -m 755 $(APPNAME) $(DESTDIR)/$(PREFIX)/$(BINDIR)/$(APPNAME)
	install -D -m 644 man1/* $(DESTDIR)/$(PREFIX)/$(MANDIR)/man1/
	install -D -m 644 doc/* $(DESTDIR)/$(PREFIX)/$(DOCDIR)/$(APPNAME)/

uninstall:
	rm -f $(DESTDIR)/$(PREFIX)/$(BINDIR)/$(APPNAME)
	rm -f $(DESTDIR)/$(PREFIX)/$(MANDIR)/man1/$(APPNAME).1
	rm -f $(DESTDIR)/$(PREFIX)/$(DOCDIR)/$(TARGET)/$(TARGET).txt

-include $(DEPS)

.PHONY: clean install

