CC=gcc
CFLAGS=-I.
LDLIBS = $(shell sdl2-config --libs)

notpong: notpong.o 
	$(CC)  -O2 -std=c11 -o notpong notpong.c $(LDLIBS)
