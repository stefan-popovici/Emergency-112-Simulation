CC = gcc
CFLAGS = -Wall -Wextra -g

# Regula principala
build: simulator

# Compilarea executabilului
simulator: main.o functii.o
	$(CC) $(CFLAGS) -o simulator main.o functii.o

# Compilarea fisierelor sursa
main.o: main.c simulator.h
	$(CC) $(CFLAGS) -c main.c

functii.o: functii.c simulator.h
	$(CC) $(CFLAGS) -c functii.c

# Regula de curatare
clean:
	rm -f *.o simulator