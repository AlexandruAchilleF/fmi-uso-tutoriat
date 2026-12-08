# Tutoriatul 7: Procese, `fork()` și `wait()`

> **Disciplina:** Utilizarea Sistemelor de Operare (USO)  
> **Instituție:** Facultatea de Matematică și Informatică, Universitatea din București  
> **Timp estimat:** 90 minute (15 min Idei, 60 min Live Terminal, 10 min Quiz Kahoot, 5 min Concluzii)  
> **Merge pe:** Linux și macOS

---

## Cuprins

1. [Obiective de Învățare](#1-obiective-de-învățare)
2. [Breviar Teoretic](#2-breviar-teoretic)
   - [2.1. Proces, PID, PPID](#21-proces-pid-ppid)
   - [2.2. `fork()`: un proces devine doi](#22-fork-un-proces-devine-doi)
   - [2.3. `wait()` și `waitpid()`](#23-wait-și-waitpid)
   - [2.4. Zombie și orfan](#24-zombie-și-orfan)
3. [Tabel Sinoptic](#3-tabel-sinoptic)
4. [Exercițiul C: părinte și copil](#4-exercițiul-c-părinte-și-copil)
5. [Structura Directorului & Ghid Practic de Rulare](#5-structura-directorului--ghid-practic-de-rulare)
6. [Capcane Uzuale de Examen & Erori Frecvente](#6-capcane-uzuale-de-examen--erori-frecvente)

---

## 1. Obiective de Învățare

La finalul acestei ședințe, fiecare student va fi capabil:
- Să spună ce e un proces, ce e PID-ul și PPID-ul lui.
- Să facă un proces copil cu `fork()` și să deosebească părintele de copil după valoarea întoarsă.
- Să explice de ce copilul are propria copie a variabilelor (Copy-on-Write).
- Să aștepte copilul cu `waitpid()` și să-i citească codul de ieșire.
- Să recunoască un proces zombie și un proces orfan.

---

## 2. Breviar Teoretic

### 2.1. Proces, PID, PPID

Un **proces** e un program care rulează: codul lui, memoria lui, fișierele deschise. Fiecare proces are:
- **PID**: numărul lui unic, dat de `getpid()`;
- **PPID**: PID-ul părintelui, procesul care l-a pornit, dat de `getppid()`.

Când scrii `./exercitiu` în terminal, `bash` e părintele. Primul proces (PID 1) e `systemd`/`init` pe Linux, `launchd` pe Mac.

```bash
$ echo $$                      # PID-ul shell-ului
1084
$ ps -o pid,ppid,stat,cmd
  PID  PPID STAT CMD
 1084  1083 Ss   bash
 1101  1084 R+   ps -o pid,ppid,stat,cmd
```

---

### 2.2. `fork()`: un proces devine doi

`fork()` face o **copie** a procesului care îl apelează. E apelat o dată, dar se **întoarce de două ori**:

| Valoarea întoarsă | Unde | Ce înseamnă |
| :--- | :--- | :--- |
| `-1` | în părinte | eroare, nu s-a făcut niciun copil |
| `0` | în copil | „eu sunt copilul” |
| `> 0` | în părinte | PID-ul copilului nou |

```c
int x = 10;
pid_t pid = fork();
if (pid == -1) { perror("fork"); return 1; }
if (pid == 0) {          /* doar copilul intră aici */
    x = 99;              /* schimbă doar copia lui */
    exit(7);             /* copilul se oprește */
}
/* aici e doar părintele: x e tot 10 */
```

> [!NOTE]
> **Copy-on-Write (COW):** după `fork`, părintele și copilul folosesc aceleași pagini de memorie. O pagină se copiază abia când unul din ei scrie în ea. De aceea `fork` e rapid, iar `x = 99` în copil nu se vede în părinte.

---

### 2.3. `wait()` și `waitpid()`

Părintele se oprește până se termină copilul și primește codul cu care a ieșit.

```c
int status;
waitpid(pid, &status, 0);              /* sau wait(&status) pentru orice copil */
if (WIFEXITED(status))                 /* a ieșit normal (exit / return)? */
    printf("cod %d\n", WEXITSTATUS(status));   /* exit(7) -> 7 */
```

> [!TIP]
> Este exact ce face `bash` cu programele voastre: așteaptă să se termine și pune codul în `$?`.

---

### 2.4. Zombie și orfan

| | Ce s-a întâmplat | Ce vezi |
| :--- | :--- | :--- |
| **Zombie** | copilul s-a terminat, dar părintele **n-a făcut încă `wait`** | `ps`: starea `Z`, `<defunct>` |
| **Orfan** | părintele s-a terminat **înaintea** copilului | `getppid()` din copil devine `1` (e adoptat) |

```bash
$ ./zombie & sleep 1           # părintele doarme 30 s fără wait
parinte 980: nu fac wait, dorm 30 s
$ ps -o pid,ppid,stat,cmd
  PID  PPID STAT CMD
  980   968 S    ./zombie
  983   980 Z    [zombie] <defunct>
```

Stări în coloana `STAT` din `ps`: **R** rulează, **S** doarme/așteaptă, **Z** zombie.

---

## 3. Tabel Sinoptic

| Sintaxă | Pe scurt | Manual |
| :--- | :--- | :--- |
| `getpid()`, `getppid()` | PID-ul meu, PID-ul părintelui | `man 2 getpid` |
| `pid_t pid = fork();` | `-1` eroare, `0` în copil, PID-ul copilului în părinte | `man 2 fork` |
| `exit(cod)` | termină procesul cu un cod (0–255) | `man 3 exit` |
| `wait(&status)` | așteaptă orice copil | `man 2 wait` |
| `waitpid(pid, &status, 0)` | așteaptă copilul cu acel PID | `man 2 waitpid` |
| `WIFEXITED(s)`, `WEXITSTATUS(s)` | a ieșit normal? cu ce cod? | `man 2 wait` |
| `ps -o pid,ppid,stat,cmd`, `echo $$` | procesele din terminal, PID-ul shell-ului | `man 1 ps` |

---

## 4. Exercițiul C: părinte și copil

Programul `exercitiu.c` face un copil. Copilul își schimbă `x` în 99 și iese cu codul 7. Părintele îl așteaptă și afișează codul.

Sunt doar **3 TODO-uri**, de 1–3 linii, iar codul fiecăruia e scris în comentariu:

1. **`pid = fork();`** și, dacă e `-1`, `perror("fork")` și `return 1`.
2. **`exit(7);`** la finalul ramurii copilului.
3. **`waitpid(pid, &status, 0);`** și `cod = WEXITSTATUS(status)` dacă `WIFEXITED(status)`.

Restul (`printf`-urile, `x = 99`, `fflush`) e deja scris. Scheletul compilează și rulează din prima. Rulați `make run` după fiecare TODO și urmăriți ce se schimbă:

```bash
$ ./exercitiu                      # la final
Inainte de fork: un singur proces, PID=883, x=10
[copil]   PID=885, PPID=883, x=99
[parinte] PID=883, x=10
[parinte] copilul 885 s-a terminat cu codul 7
```

| După | Ce vedeți |
| :--- | :--- |
| nimic rezolvat | doar liniile părintelui, cu `-1` |
| TODO 1 | liniile `[parinte]` apar **de două ori**: copilul rulează și codul părintelui |
| TODO 2 | copilul se oprește, dar codul e încă `-1` și ordinea liniilor nu e sigură |
| TODO 3 | ca mai sus, cu codul `7` |

---

## 5. Structura Directorului & Ghid Practic de Rulare

```text
tutoriat-07/
├── README.md                      # Prezentul breviar și ghid
├── slides.html                    # Slide-urile interactive (deschide în browser, navighezi cu ← →)
├── slides.pdf                     # Export static al slide-urilor, pentru printat
├── img/                           # Capturile de terminal folosite în slide-uri
├── schelet/                       # Codul de lucru pentru studenți
│   ├── Makefile                   # Compilare, rulare, teste
│   └── exercitiu.c                # Părinte și copil, cu 3 instrucțiuni /* TODO */
└── solutii/                       # Soluțiile complete
    ├── Makefile
    └── exercitiu.c
```

### Pași de urmat la laborator:

1. **Intrați în directorul scheletului:**
   ```bash
   cd tutoriat-07/schelet
   ```
2. **Deschideți `exercitiu.c`** și rezolvați `/* TODO 1..3 */`, rulând `make run` după fiecare.
3. **Testați:**
   ```bash
   make            # compilează cu -Wall -Wextra -std=c11 -pedantic -g
   make test       # 2 teste: o rulare normală și ieșirea trimisă într-un fișier
   ```
4. **Curățați fișierele generate:** `make clean`.

Pe macOS: o singură dată `xcode-select --install`, apoi aceleași comenzi. `fork`, `waitpid` și `getppid` sunt POSIX și merg la fel.

---

## 6. Capcane Uzuale de Examen & Erori Frecvente

### Capcana 1: lipsește `exit()` în copil
- **Cauză:** după `if`, copilul merge mai departe și rulează și codul părintelui.
- **Remediere:** `exit(cod);` la finalul ramurii `if (pid == 0) { ... }`.

### Capcana 2: `fork()` într-un `for`
- **Cauză:** fiecare copil continuă bucla și face și el `fork`. 3 pași fără `exit` dau 2³ = 8 procese, nu 4.
- **Remediere:** copilul face `exit()` în interiorul buclei.

### Capcana 3: fără `wait`
- **Cauză:** copilul terminat rămâne zombie, iar părintele nu-i află codul.
- **Remediere:** `waitpid(pid, &status, 0)` în părinte.

### Capcana 4: prima linie apare de două ori când scrieți în fișier
- **Cauză:** `printf` ține textul într-un buffer. Cu `> fisier` bufferul nu se golește la `\n`, iar copilul îl moștenește la `fork`.
- **Remediere:** `fflush(stdout);` înainte de `fork()`.

### Capcana 5: `cod = status`
- **Cauză:** `status` conține mai multe informații împachetate. Pentru `exit(7)` valoarea e `1792`, nu `7`.
- **Remediere:** `if (WIFEXITED(status)) cod = WEXITSTATUS(status);`
