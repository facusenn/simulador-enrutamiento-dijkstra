CC      = gcc
CFLAGS  = -std=c11 -Wall -Wextra -Werror -g -O0
TARGET  = simulador_rutas
OBJS    = main.o grafo.o dijkstra.o enrutamiento.o lista_adyacencia.o tests.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

test: all
	./$(TARGET) --test

clean:
	rm -f $(OBJS) $(TARGET)

valgrind: $(TARGET)
	valgrind --leak-check=full --error-exitcode=1 ./$(TARGET) --test

.PHONY: all run test clean valgrind