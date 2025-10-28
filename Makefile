# Makefile for Lab 4 Client-Server Program

CC = gcc
CFLAGS = -Wall -g

# Object files
OBJS = list.o

# Targets
all: client server

client: client.c $(OBJS)
	$(CC) $(CFLAGS) -o client client.c $(OBJS)

server: server.c $(OBJS)
	$(CC) $(CFLAGS) -o server server.c $(OBJS)

list.o: list.c list.h
	$(CC) $(CFLAGS) -c list.c

clean:
	rm -f *.o client server
