/**
 * USO - Tutoriat 07: Procese I, fork() si wait()
 * FMI, Universitatea din Bucuresti
 *
 * Fisier: solutii/exercitiu.c
 * Scop: Solutia completa. Parintele face un copil cu fork(), copilul isi schimba
 *       variabila x si se termina cu codul 7, parintele il asteapta cu waitpid()
 *       si afiseaza codul cu care s-a terminat.
 *
 *       - fork() intoarce de DOUA ori: 0 in copil, PID-ul copilului in parinte
 *         (sau -1 o singura data, daca nu se poate face copilul)
 *       - copilul primeste o COPIE a memoriei: daca schimba x, parintele nu vede
 *       - waitpid() opreste parintele pana se termina copilul si ii citeste codul
 *
 * Rulare:
 *       ./exercitiu
 *       Inainte de fork: un singur proces, PID=1234, x=10
 *       [copil]   PID=1235, PPID=1234, x=99
 *       [parinte] PID=1234, x=10
 *       [parinte] copilul 1235 s-a terminat cu codul 7
 */

#define _XOPEN_SOURCE 700

#include <stdio.h>      /* printf, perror, fflush */
#include <stdlib.h>     /* exit */
#include <unistd.h>     /* fork, getpid, getppid */
#include <sys/types.h>  /* pid_t */
#include <sys/wait.h>   /* waitpid, WIFEXITED, WEXITSTATUS */

int main(void) {
    int x = 10;

    printf("Inainte de fork: un singur proces, PID=%d, x=%d\n", (int)getpid(), x);
    fflush(stdout);   /* golim bufferul, altfel copilul il mosteneste si linia apare de doua ori */

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        return 1;
    }

    if (pid == 0) {
        /* ===== COPILUL (fork a intors 0) ===== */
        x = 99;   /* schimba doar copia lui */
        printf("[copil]   PID=%d, PPID=%d, x=%d\n", (int)getpid(), (int)getppid(), x);
        exit(7);  /* copilul se opreste aici */
    }

    /* ===== PARINTELE (fork a intors PID-ul copilului) ===== */
    int status = 0;
    int cod = -1;

    waitpid(pid, &status, 0);
    if (WIFEXITED(status)) {
        cod = WEXITSTATUS(status);
    }

    printf("[parinte] PID=%d, x=%d\n", (int)getpid(), x);
    printf("[parinte] copilul %d s-a terminat cu codul %d\n", (int)pid, cod);
    return 0;
}
