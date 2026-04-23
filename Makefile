CC = gcc
CFLAGS = -Wall -Wextra -ggdb

BASH_GOLD  := $(shell printf "\033[1;38;2;255;165;0m")
BASH_GREEN := $(shell printf "\033[1;32m")
BASH_RED := $(shell printf "\033[1;31m")
BASH_RST   := $(shell printf "\033[0m")

BUILD = build
TARGET = $(BUILD)/app
SRCS := $(shell find . -name '*.c')
HEADERS := $(shell find . -name '*.h')
OBJS := $(patsubst %.c, $(BUILD)/%.o, $(SRCS))

all: $(BUILD) $(TARGET)
	@printf "$(BASH_GREEN)Compilation finished successfully.$(BASH_RST)\n"

$(BUILD):
	@printf "$(BASH_GOLD)[Creating build directory] $(BASH_RST)";
	mkdir -p $(BUILD)

$(TARGET): $(OBJS)
	@printf "$(BASH_GOLD)[Linking] $(BASH_RST)"
	$(CC) $(CFLAGS) $^ -o $@

$(BUILD)/%.o: ./%.c | $(BUILD)
	@printf "$(BASH_GOLD)[Compiling $<] $(BASH_RST)"
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -rf build
