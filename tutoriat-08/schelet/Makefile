# USO - Tutoriat 08: Makefile pentru scheletul de laborator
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

# Testele dau comenzile prin pipe, nu de la tastatura. Programul observa asta
# (isatty) si scrie singur fiecare comanda dupa prompt, ca sa se vada ce a rulat.
test: all
	@echo "=========================================================="
	@echo "Test 1: Comenzi externe (fork + execvp + waitpid)"
	@echo "Comenzi: echo salut | false | nu_exista | exit"
	@echo "Asteptat: salut, apoi [cod 1], apoi 'comanda negasita' si [cod 127]"
	@echo "=========================================================="
	printf 'echo salut\nfalse\nnu_exista\nexit\n' | ./$(TARGET)
	@echo ""
	@echo ""
	@echo "=========================================================="
	@echo "Test 2: Comanda interna cd (chdir in shell, nu in copil)"
	@echo "Comenzi: cd .. | pwd | sfarsit de fisier (ca Ctrl+D)"
	@echo "Asteptat: prompt-ul si pwd arata folderul parinte"
	@echo "=========================================================="
	printf 'cd ..\npwd\n' | ./$(TARGET)

clean:
	rm -f $(TARGET) $(OBJS) *.o *.out
