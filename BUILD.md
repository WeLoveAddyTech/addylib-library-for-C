# BUILD.md - Compilare addylib su Windows (MSYS2 UCRT64 + gcc)

1. **Installa MSYS2** da https://www.msys2.org e completa l'installazione.
2. **Apri il terminale "MSYS2 UCRT64"** (icona gialla/arancione, non MSYS o MINGW32).
3. **Aggiorna i pacchetti**: `pacman -Syu` (se chiede di chiudere il terminale, riaprilo e rilancia `pacman -Su`).
4. **Installa toolchain e make**:
   ```
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make make unzip
   ```
5. **Verifica**: `gcc --version` e `make --version`.
6. **Estrai lo zip** e vai nella cartella (esempio per `C:\Users\Tu\Downloads`):
   ```
   cd /c/Users/Tu/Downloads
   unzip addylib.zip && cd addylib
   ```
7. **Compila tutto** (libreria + esempi): `make`
   - Risultati in `BUILD/`: `libaddylib.a`, `hello.exe`, `files.exe`.
8. **Esegui i test**: `make test` (attesi: `N/N test ok`).
9. **Esegui gli esempi**: `./BUILD/hello.exe` e `./BUILD/files.exe`
10. **Pulisci**: `make clean`

## Usarla nei tuoi progetti
```
gcc -std=c11 -Wall -I/percorso/addylib/INCLUDE main.c /percorso/addylib/BUILD/libaddylib.a -o main.exe
```
Nel sorgente: `#include "addylib.h"`.

Alternativa senza make: `gcc -std=c11 -IINCLUDE main.c SRC/addylib.c -o main.exe`.

## Linux / macOS
Stessi comandi: `make && make test` (serve solo gcc/clang e make).

## Problemi comuni
- `make: command not found` -> installa `make` (passo 4).
- `gcc: command not found` -> stai usando il terminale sbagliato: apri **UCRT64**.
