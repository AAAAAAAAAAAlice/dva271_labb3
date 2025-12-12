TARGET = main
LIBS = -lm -li2c
CC = gcc
CFLAGS = -g -Wall

.PHONY: default all clean

default: $(TARGET)
all: default

OBJECTS = $(patsubst src/%.c, build/%.o, $(wildcard src/*.c))
HEADERS = $(wildcard src/*.h)

build/%.o: src/%.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

.PRECIOUS: $(TARGET) $(OBJECTS)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -I/usr/include -Wall $(LIBS) -o $@

clean:
	-rm -f build/*.o
	-rm -f $(TARGET)