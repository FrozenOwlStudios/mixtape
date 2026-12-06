CC=gcc
CFLAGS=-I.
LDLIBS = $(shell sdl2-config --libs)

OUT_DIR = out
TARGET = $(OUT_DIR)/pong

SRC = notpong.c
OBJ = $(SRC:%.c=$(OUT_DIR)/%.o)

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDLIBS)

$(OUT_DIR)/%.o: %.c | $(OUT_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(OUT_DIR):
	mkdir -p $(OUT_DIR)
