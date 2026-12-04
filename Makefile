CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -O2 -pthread
TARGET = dotsandboxes
OBJS = main.o board.o game.o bot.o network.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

main.o: main.c game.h network.h
	$(CC) $(CFLAGS) -c main.c

board.o: board.c board.h
	$(CC) $(CFLAGS) -c board.c

game.o: game.c game.h board.h bot.h network.h
	$(CC) $(CFLAGS) -c game.c

bot.o: bot.c bot.h board.h
	$(CC) $(CFLAGS) -c bot.c

clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean

network.o: network.c network.h game.h
	$(CC) $(CFLAGS) -c network.c
