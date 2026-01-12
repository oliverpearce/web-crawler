CC = gcc
CFLAGS = -Wall -Wextra -gdwarf-4 -g
LFLAGS = -lm -lcurl
EXEC = crawler

SOURCES = $(wildcard *.c)
HEADERS = $(wildcard *.h)

.PHONY: clean

all: $(EXEC)

$(EXEC): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $(EXEC) $(SOURCES) $(LFLAGS)

clean:
	rm $(EXEC)
