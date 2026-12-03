# addylib

Libreria C11 minimale (header `INCLUDE/addylib.h` + `SRC/addylib.c`), senza dipendenze, per le cose che servono ogni giorno. Tutto usa il prefisso `ady_`.

| Area | Funzioni principali |
|---|---|
| Memoria | `ady_alloc`, `ady_grow` (abort su errore, mai NULL) |
| Stringhe | `ady_dup`, `ady_fmt`, `ady_trim`, `ady_lower/upper`, `ady_starts/ends`, `ady_replace`, `ady_split/join`, `ady_to_int/double` |
| Vettore generico | `AdyVec`: `ady_vec_init/push/pop/at/clear/free`, `ADY_VEC_GET` |
| Hashmap | `AdyMap`: `ady_map_new/set/get/has/del/len/each/free` |
| File | `ady_file_read/write/append/exists/lines` |
| Log | `ady_info/warn/error/debug`, `ady_log_level` |
| Tempo/Random | `ady_now_ms`, `ady_sleep_ms`, `ady_seed`, `ady_rand`, `ady_rand_range`, `ady_rand_double`, `ady_hash` |
| Macro | `ADY_ARRLEN`, `ADY_MIN/MAX/CLAMP`, `ADY_SWAP` |

## Esempio
```c
#include "addylib.h"
int main(void) {
    char *s = ady_fmt("  ciao %s  ", "mondo");
    ady_info("[%s]", ady_trim(s));
    free(s);
}
```

## Struttura
`INCLUDE/` header · `SRC/` implementazione · `EXAMPLES/` esempi · `TESTS/` test · `BUILD/` output · `Makefile` · `BUILD.md` (istruzioni MSYS2 UCRT64).

Compilare: `make` — Testare: `make test`. Dettagli in [BUILD.md](BUILD.md).

Note: le funzioni che ritornano memoria allocata vanno liberate con `free()` (o `ady_split_free`). Non e' thread-safe (RNG e log globali). Licenza: MIT.
