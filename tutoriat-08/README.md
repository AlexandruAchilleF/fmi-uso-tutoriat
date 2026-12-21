# Tutoriatul 8: Familia `exec`, Mediul și un Mini-Shell

> **Disciplina:** Utilizarea Sistemelor de Operare (USO)  
> **Instituție:** Facultatea de Matematică și Informatică, Universitatea din București  
> **Timp estimat:** 90 minute (15 min Idei, 60 min Live Terminal, 10 min Quiz Kahoot, 5 min Concluzii)  
> **Merge pe:** Linux și macOS

---

## Cuprins

1. [Obiective de Învățare](#1-obiective-de-învățare)
2. [Breviar Teoretic](#2-breviar-teoretic)
   - [2.1. `exec`: același proces, alt program](#21-exec-același-proces-alt-program)
   - [2.2. Familia `exec`: l, v, p, e](#22-familia-exec-l-v-p-e)
   - [2.3. Mediul procesului și `PATH`](#23-mediul-procesului-și-path)
   - [2.4. Cum rulează shell-ul o comandă: `fork` + `exec` + `wait`](#24-cum-rulează-shell-ul-o-comandă-fork--exec--wait)
   - [2.5. Comenzi interne și externe](#25-comenzi-interne-și-externe)
3. [Tabel Sinoptic](#3-tabel-sinoptic)
4. [Exercițiul C: un mini-shell](#4-exercițiul-c-un-mini-shell)
5. [Structura Directorului & Ghid Practic de Rulare](#5-structura-directorului--ghid-practic-de-rulare)
6. [Capcane Uzuale de Examen & Erori Frecvente](#6-capcane-uzuale-de-examen--erori-frecvente)

---

## 1. Obiective de Învățare

La finalul acestei ședințe, fiecare student va fi capabil:
- Să explice ce face `exec`: înlocuiește programul, dar păstrează procesul (același PID).
- Să aleagă din familia `exec` după litere (`l`, `v`, `p`, `e`) și să folosească `execvp()`.
- Să spună ce e mediul unui proces, ce face `export` și cum caută `execvp` în `PATH`.
- Să descrie cum rulează shell-ul o comandă: `fork`, `exec` în copil, `wait` în părinte.
- Să explice de ce `cd` trebuie să fie comandă internă.

---

## 2. Breviar Teoretic

### 2.1. `exec`: același proces, alt program

`exec` **nu** face un proces nou. Aruncă programul vechi din procesul curent și încarcă altul în locul lui.

| Se schimbă | Rămâne la fel |
| :--- | :--- |
| codul, variabilele, stiva, heap-ul | PID-ul, PPID-ul |
| | mediul, directorul curent, fișierele deschise |

```c
char *args[] = {"ls", "-l", NULL};
execvp(args[0], args);
/* aici ajungem DOAR dacă execvp a eșuat (întoarce -1) */
perror("execvp");
exit(127);
```

> [!NOTE]
> Dacă `exec` reușește, **nu se mai întoarce**: codul de după el nu mai există. De aceea, după un `exec`, scriem doar tratarea erorii.

În terminal se vede cu `exec` din bash: procesul își păstrează PID-ul, dar devine alt program.

```bash
$ bash                       # un bash nou
$ echo $$
1964
$ exec ps -o pid,ppid,cmd    # bash-ul 1964 devine ps
  PID  PPID CMD
 1913  1912 bash -i
 1964  1913 ps -o pid,ppid,cmd
$ echo $$                    # ps s-a terminat, suntem în bash-ul de dinainte
1913
```

---

### 2.2. Familia `exec`: l, v, p, e

Toate fac același lucru. Literele de după `exec` spun cum dai argumentele:

| Literă | Înseamnă |
| :--- | :--- |
| `l` | **listă**: argumentele unul câte unul, apoi `NULL` |
| `v` | **vector**: un tablou `char *args[]` terminat cu `NULL` |
| `p` | caută programul în **PATH**: scrii `"ls"`, nu `"/bin/ls"` |
| `e` | îi dai tu **mediul** (rar folosit) |

```c
execl ("/bin/ls", "ls", "-l", "/tmp", NULL);
execlp("ls",      "ls", "-l", "/tmp", NULL);
char *args[] = {"ls", "-l", "/tmp", NULL};
execv ("/bin/ls", args);
execvp("ls",      args);        /* o folosim azi */
```

> [!TIP]
> `args[0]` e numele comenzii și ajunge `argv[0]` în programul nou. De aceea `"ls"` apare de două ori la `execlp`.

---

### 2.3. Mediul procesului și `PATH`

**Mediul** e o listă de variabile `NUME=valoare` (`HOME`, `USER`, `PATH`...). O vezi cu `env`. În C: `getenv("HOME")`, sau toată lista în `extern char **environ;`.

Copilul primește o **copie** a mediului la `fork`, iar `exec` o păstrează. O variabilă de shell ajunge în mediu doar după `export`:

```bash
$ NUME=Ana
$ bash -c 'echo "copilul vede: $NUME"'
copilul vede:
$ export NUME
$ bash -c 'echo "copilul vede: $NUME"'
copilul vede: Ana
```

`execvp("ls", ...)` caută `ls` în fiecare folder din `PATH`, pe rând (`/usr/local/bin:/usr/bin:/bin`), și îl rulează pe primul găsit. Dacă numele conține `/` (de ex. `./exercitiu`), nu mai caută: rulează exact acel fișier.

---

### 2.4. Cum rulează shell-ul o comandă: `fork` + `exec` + `wait`

```c
pid_t pid = fork();
if (pid == 0) {                  /* copilul devine comanda */
    execvp(args[0], args);
    fprintf(stderr, "%s: comanda negasita\n", args[0]);
    exit(127);
}
waitpid(pid, &status, 0);        /* shell-ul așteaptă, apoi afișează prompt-ul */
```

Codul 127 e cel pe care îl dă și `bash` pentru „command not found”.

---

### 2.5. Comenzi interne și externe

| | Cine o face | Exemple |
| :--- | :--- | :--- |
| **internă** (builtin) | shell-ul însuși, fără `fork` | `cd`, `exit`, `export`, `echo` |
| **externă** | un program din `PATH`, cu `fork` + `exec` | `ls`, `cat`, `ps`, `gcc` |

```bash
$ type cd exit cat ps
cd is a shell builtin
exit is a shell builtin
cat is /usr/bin/cat
ps is /usr/bin/ps
```

Fiecare proces are **directorul lui curent**. Dacă `cd` ar rula într-un copil, copilul și-ar schimba directorul și ar muri, iar shell-ul ar rămâne pe loc. De aceea shell-ul face `chdir()` el însuși.

---

## 3. Tabel Sinoptic

| Sintaxă | Pe scurt | Manual |
| :--- | :--- | :--- |
| `execvp(nume, args)` | rulează programul `nume` (căutat în `PATH`); `-1` doar la eroare | `man 3 exec` |
| `execlp(nume, a0, a1, ..., NULL)` | la fel, argumentele unul câte unul | `man 3 exec` |
| `getenv("HOME")` | valoarea unei variabile de mediu (sau `NULL`) | `man 3 getenv` |
| `extern char **environ;` | tot mediul, ca listă terminată cu `NULL` | `man 7 environ` |
| `getcwd(buf, size)` | directorul curent | `man 3 getcwd` |
| `chdir(cale)` | schimbă directorul curent al procesului | `man 2 chdir` |
| `env`, `export X`, `type cmd` | mediul, pune `X` în mediu, internă sau externă? | `man 1 bash` |

---

## 4. Exercițiul C: un mini-shell

Programul `exercitiu.c` e un shell mic: afișează un prompt cu directorul curent, citește o comandă, o împarte în cuvinte și o rulează. `exit` (sau Ctrl+D) îl închide.

Sunt doar **3 TODO-uri**, de 1–4 linii, iar codul fiecăruia e scris în comentariu:

1. **`execvp(args[0], args);`** în copil: comanda chiar rulează.
2. **`waitpid(pid, &status, 0);`** în shell și, dacă codul nu e 0, `printf("[cod %d]\n", ...)`.
3. **`cd` intern**: `chdir(args[1])`, sau `getenv("HOME")` dacă lipsește argumentul, apoi `continue`.

Restul (prompt-ul cu `getcwd`, citirea, împărțirea în cuvinte, `exit`, `fork`) e deja scris. Scheletul compilează și rulează din prima. Rulați `make run` după fiecare TODO:

```bash
$ ./exercitiu                      # la final
mini:/home/student/tutoriat-08/schelet$ echo salut
salut
mini:/home/student/tutoriat-08/schelet$ cd ..
mini:/home/student/tutoriat-08$ false
[cod 1]
mini:/home/student/tutoriat-08$ exit
```

| După | Ce vedeți |
| :--- | :--- |
| nimic rezolvat | orice comandă: `comanda negasita` |
| TODO 1 | comenzile rulează, dar prompt-ul apare **înainte** de rezultat |
| TODO 2 | ordinea e bună, apar `[cod 1]`, `[cod 127]`; `cd ..` dă `comanda negasita` și folderul nu se schimbă |
| TODO 3 | `cd ..` schimbă prompt-ul; `cd` singur duce în `HOME` |

> [!NOTE]
> Pe macOS, fără TODO 3, `cd ..` nu dă eroare: există un program `/usr/bin/cd`. Rulează într-un copil, deci folderul shell-ului tot nu se schimbă.

---

## 5. Structura Directorului & Ghid Practic de Rulare

```text
tutoriat-08/
├── README.md                      # Prezentul breviar și ghid
├── slides.html                    # Slide-urile interactive (deschide în browser, navighezi cu ← →)
├── slides.pdf                     # Export static al slide-urilor, pentru printat
├── img/                           # Capturile de terminal folosite în slide-uri
├── schelet/                       # Codul de lucru pentru studenți
│   ├── Makefile                   # Compilare, rulare, teste
│   └── exercitiu.c                # Mini-shell, cu 3 instrucțiuni /* TODO */
└── solutii/                       # Soluțiile complete
    ├── Makefile
    └── exercitiu.c
```

### Pași de urmat la laborator:

1. **Intrați în directorul scheletului:**
   ```bash
   cd tutoriat-08/schelet
   ```
2. **Deschideți `exercitiu.c`** și rezolvați `/* TODO 1..3 */`, rulând `make run` după fiecare (ieșiți cu `exit`).
3. **Testați:**
   ```bash
   make            # compilează cu -Wall -Wextra -std=c11 -pedantic -g
   make test       # 2 teste: comenzi externe (echo, false, nu_exista) și cd
   ```
   Testele dau comenzile prin pipe. Programul își dă seama (cu `isatty`) și scrie singur fiecare comandă după prompt.
4. **Curățați fișierele generate:** `make clean`.

Pe macOS: o singură dată `xcode-select --install`, apoi aceleași comenzi. `execvp`, `chdir` și `getcwd` sunt POSIX și merg la fel.

---

## 6. Capcane Uzuale de Examen & Erori Frecvente

### Capcana 1: lista de argumente fără `NULL`
- **Cauză:** `execvp` nu știe câte argumente sunt; merge până dă de `NULL` și citește gunoi.
- **Remediere:** `args[n] = NULL;` (sau `NULL` ca ultim argument la `execlp`).

### Capcana 2: lipsește `args[0]`
- **Cauză:** primul element din `args` devine `argv[0]`, numele programului. `{"-l", NULL}` pierde opțiunea `-l`.
- **Remediere:** `char *args[] = {"ls", "-l", NULL};`

### Capcana 3: cod după `exec` care „nu rulează”
- **Cauză:** dacă `exec` reușește, procesul e alt program; ce urmează rulează doar la eroare.
- **Remediere:** după `exec` scrieți doar mesajul de eroare și `exit`.

### Capcana 4: lipsește `exit()` după un `exec` eșuat
- **Cauză:** copilul continuă bucla shell-ului; acum citesc două mini-shell-uri din același terminal.
- **Remediere:** `exit(127);` imediat după mesajul de eroare.

### Capcana 5: `cd` făcut în copil
- **Cauză:** `chdir` schimbă directorul doar procesului care îl apelează.
- **Remediere:** `cd` e comandă internă: `chdir()` direct în shell, fără `fork`.
