CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -Iinclude
SRC = src/main.c src/structs.c src/commands.c
OUT = tema1

build:
	$(CC) $(CFLAGS) $(SRC) -o $(OUT)

run: build
	./$(OUT)

clean:
	rm -f $(OUT) tema1.out tema1.in rezultat_valgrind.txt
