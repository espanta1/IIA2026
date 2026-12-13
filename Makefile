CC = gcc
CFLAGS = -Wall -Wextra -std=c99

OBJ = main.o utils.o funcao.o algoritmo.o

projetos: $(OBJ)
	$(CC) $(CFLAGS) -o projetos $(OBJ) -lm

main.o: main.c utils.h funcao.h algoritmo.h
utils.o: utils.c utils.h
funcao.o: funcao.c funcao.h utils.h
algoritmo.o: algoritmo.c algoritmo.h funcao.h utils.h

clean:
	rm -f *.o projetos
