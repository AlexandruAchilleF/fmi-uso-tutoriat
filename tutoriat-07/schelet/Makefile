# USO - Tutoriat 07: Makefile pentru scheletul de laborator
# FMI, Universitatea din Bucuresti
# Merge la fel pe Linux (gcc) si pe macOS (acolo "gcc" este de fapt clang).

CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -pedantic -g
TARGET = exercitiu
SRCS = exercitiu.c
OBJS = $(SRCS:.c=.o)

.PHONY: all run clean test

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

run: all
	./$(TARGET)

test: all
	@echo "=========================================================="
	@echo "Test 1: O rulare (4 linii; copilul are x=99, parintele x=10, codul 7)"
	@echo "Comanda: ./$(TARGET)"
	@echo "=========================================================="
	./$(TARGET); echo "Cod de retur (echo \$$?): $$?"
	@echo ""
	@echo "=========================================================="
	@echo "Test 2: Iesirea intr-un fisier (\"Inainte de fork\" apare o singura data)"
	@echo "Comanda: ./$(TARGET) > iesire.txt; cat iesire.txt"
	@echo "=========================================================="
	./$(TARGET) > iesire.txt; cat iesire.txt; rm -f iesire.txt

clean:
	rm -f $(TARGET) $(OBJS) *.o *.out iesire.txt
