CC = gcc
CFLAGS = -Wall -Wextra -Iinc

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	LDFLAGS = -lncurses
else
	LDFLAGS = -lncursesw
endif

BUILD_DIR = build
SRCS = main.c \
       inc/patterns/patterns.c \
       inc/engine/engine.c \
       inc/history/history.c \
       inc/ui/ui.c

OBJS = $(patsubst %.c,$(BUILD_DIR)/%.o,$(SRCS))
TARGET = $(BUILD_DIR)/game_of_life

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDFLAGS)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)

.PHONY: all clean
