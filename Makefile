CC = gcc
CFLAGS = -Wall -Wextra

SRC = main.c dict.c

test: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o test

clean:
	rm -f test

.PHONY: clean