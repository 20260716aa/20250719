CC = gcc
CFLAGS = -I./include -Wall -g

.PHONY: all clean

all: Mod/copy
	cd src && make

Mod/copy: Mod/copy.c include/process_copy.h
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f Mod/copy process_copy
	cd src && make clean
