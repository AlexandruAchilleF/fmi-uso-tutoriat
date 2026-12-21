/**
 * USO - Tutoriat 08: Procese II, exec, mediu si un mini-shell
 * FMI, Universitatea din Bucuresti
 *
 * Fisier: schelet/exercitiu.c
 * Scop: Un mini-shell: citeste o comanda, o imparte in cuvinte si o ruleaza
 *       exact cum face bash:
 *
 *       - comanda EXTERNA (ls, pwd, echo, ...): fork() -> in copil execvp()
 *         -> in parinte waitpid()
 *       - comanda INTERNA cd: o face shell-ul insusi, cu chdir(), fara fork
 *       - comanda INTERNA exit (sau Ctrl+D): iese din mini-shell
 *
 *       Citirea, impartirea in cuvinte, prompt-ul si fork() sunt deja scrise.
 *
 * Sunt doar 3 TODO-uri, de 1-4 linii fiecare. Scheletul compileaza si ruleaza
 * din prima (orice comanda spune "comanda negasita"). Dupa fiecare TODO:
 *       make run      (iesi cu exit sau Ctrl+D)
 *
 * Ce trebuie sa vezi la final:
 *       mini:/home/student/tutoriat-08/schelet$ echo salut
 *       salut
 *       mini:/home/student/tutoriat-08/schelet$ cd ..
 *       mini:/home/student/tutoriat-08$ false
 *       [cod 1]
 *       mini:/home/student/tutoriat-08$ exit
 */

#define _XOPEN_SOURCE 700

#include <stdio.h>      /* printf, fprintf, fgets, perror, fflush */
#include <stdlib.h>     /* exit, getenv */
#include <string.h>     /* strtok, strcmp */
#include <unistd.h>     /* fork, execvp, chdir, getcwd, isatty */
#include <sys/types.h>  /* pid_t */
#include <sys/wait.h>   /* waitpid, WIFEXITED, WEXITSTATUS */

#define MAX_LINIE 1024
#define MAX_ARGS  32

int main(void) {
    char linie[MAX_LINIE];
    char *args[MAX_ARGS + 1];
    char cwd[MAX_LINIE];

    while (1) {
        /* 1. Prompt-ul: directorul curent */
        if (getcwd(cwd, sizeof cwd) == NULL) {
            cwd[0] = '?';
            cwd[1] = '\0';
        }
        printf("mini:%s$ ", cwd);
        fflush(stdout);

        /* 2. Citim o linie; Ctrl+D (sfarsit de fisier) inchide shell-ul */
        if (fgets(linie, sizeof linie, stdin) == NULL) {
            printf("\n");
            break;
        }
        if (!isatty(STDIN_FILENO)) {
            printf("%s", linie);  /* comenzi venite prin pipe (make test): le afisam dupa prompt */
            fflush(stdout);
        }

        /* 3. Impartim linia in cuvinte: "ls -l /tmp" -> {"ls", "-l", "/tmp", NULL} */
        int n = 0;
        char *cuv = strtok(linie, " \t\n");
        while (cuv != NULL && n < MAX_ARGS) {
            args[n++] = cuv;
            cuv = strtok(NULL, " \t\n");
        }
        args[n] = NULL;           /* execvp vrea lista terminata cu NULL */

        if (n == 0) {
            continue;             /* linie goala */
        }

        /* 4. Comenzi INTERNE: le face shell-ul insusi */
        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        /* TODO 3: Comanda interna cd. Scrie aici:
         *             if (strcmp(args[0], "cd") == 0) {
         *                 const char *dest = args[1] ? args[1] : getenv("HOME");
         *                 if (dest == NULL || chdir(dest) == -1) perror("cd");
         *                 continue;
         *             }
         *         Incearca intai fara: "cd .." merge la copil (fork), copilul
         *         isi schimba directorul si moare, iar prompt-ul ramane la fel. */

        /* 5. Comenzi EXTERNE: fork + exec + wait */
        pid_t pid = fork();
        if (pid == -1) {
            perror("fork");
            continue;
        }

        if (pid == 0) {
            /* ===== COPILUL: devine programul cerut ===== */

            /* TODO 1: Inlocuieste copilul cu programul cerut:
             *             execvp(args[0], args);
             *         Daca merge, NU se mai intoarce: liniile de mai jos
             *         nu mai ruleaza. */

            /* ajungem aici DOAR daca execvp nu a mers */
            fprintf(stderr, "%s: comanda negasita\n", args[0]);
            exit(127);
        }

        /* ===== PARINTELE (shell-ul): asteapta comanda ===== */
        int status = 0;

        /* TODO 2: Asteapta copilul si afiseaza codul, daca nu e 0:
         *             waitpid(pid, &status, 0);
         *             if (WIFEXITED(status) && WEXITSTATUS(status) != 0)
         *                 printf("[cod %d]\n", WEXITSTATUS(status));
         *         Fara el, prompt-ul apare inaintea rezultatului comenzii. */
        (void)status; /* sterge linia asta dupa ce rezolvi TODO 2 */
    }

    return 0;
}
