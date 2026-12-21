.PHONY: play clean

CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic

play: main.c
	@$(CC) $(CFLAGS) main.c -o a.out
	@./a.out

clean:
	@rm -f a.out
