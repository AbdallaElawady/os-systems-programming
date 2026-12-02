CC = gcc
CFLAGS = -Wall -Werror

wish: wish.o stringutils.o cmdhandlers.o arrayutils.o
	$(CC) $(CFLAGS) -o wish wish.o stringutils.o cmdhandlers.o arrayutils.o

clean:
	rm -f *.o wish
