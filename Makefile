CC      ?= gcc
TARGET  := maskon
SRC     := $(wildcard src/*.c)
OBJ     := $(SRC:src/%.c=build/%.o)

CFLAGS  := -std=c11 -D_GNU_SOURCE -Wall -Wextra -Wpedantic -Werror \
           -Wshadow -Wconversion -Wformat=2 -O2 -g -MMD -MP
LDLIBS  := $(shell pkg-config --libs libnetfilter_queue libmnl) -lpcap

.PHONY: all debug clean run-pcap

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@ $(LDLIBS)

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

# Debug build: AddressSanitizer + UndefinedBehaviorSanitizer, no optimisation
debug: CFLAGS := $(filter-out -O2,$(CFLAGS)) -O0 -fsanitize=address,undefined -fno-omit-frame-pointer
debug: LDFLAGS += -fsanitize=address,undefined
debug: clean $(TARGET)

clean:
	rm -rf build $(TARGET)

-include $(OBJ:.o=.d)