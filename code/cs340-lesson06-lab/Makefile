# CS 340 Lesson 6 lab (Linux).
#   make          builds tally, mystery1 and mystery2
#   make clean    removes everything that make built
CFLAGS = -Wall -Wextra -g

all: tally mystery1 mystery2

tally: tally.o words.o
	gcc $(CFLAGS) -o tally tally.o words.o

tally.o: tally.c
	gcc $(CFLAGS) -c tally.c

words.o: words.c
	gcc $(CFLAGS) -c words.c

mystery1: mystery1.c
	gcc $(CFLAGS) -o mystery1 mystery1.c

mystery2: mystery2.c
	gcc $(CFLAGS) -o mystery2 mystery2.c

clean:
	rm -f *.o tally mystery1 mystery2

.PHONY: all clean
