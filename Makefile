CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -O2

hexview: main.c
	$(CC) $(CFLAGS) -o hexview main.c

clean:
	rm -f hexview
