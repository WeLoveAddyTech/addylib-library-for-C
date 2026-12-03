# addylib

**addylib** is a small, dependency-free C11 library that bundles the helpers programmers reach for every day: safe memory, string utilities, a generic dynamic array, a string-keyed hash map, file I/O, leveled logging, timing and random numbers.

- One header (`INCLUDE/addylib.h`) and one source file (`SRC/addylib.c`)
- Pure standard C11 (no external dependencies); Windows-friendly (MSYS2 UCRT64) and POSIX compatible
- Unique `ady_` / `Ady` / `ADY_` prefixes, so it will not clash with other code
- Compiles warning-free with `-Wall -Wextra -Wpedantic`
- Ships with examples and a test suite

Version: `1.0.0` (`ADDY_VERSION`) · License: MIT

---

## Table of contents

1. [Quick start](#quick-start)
2. [Project layout](#project-layout)
3. [Building](#building)
4. [Using addylib in your project](#using-addylib-in-your-project)
5. [API reference](#api-reference)
6. [Usage examples](#usage-examples)
7. [Memory ownership rules](#memory-ownership-rules)
8. [Design notes and limitations](#design-notes-and-limitations)
9. [Troubleshooting](#troubleshooting)
10. [License](#license)

---

## Quick start

```c
#include <stdio.h>
#include <stdlib.h>
#include "addylib.h"

int main(void) {
    char *s = ady_fmt("  hello %s  ", "world");
    ady_info("trimmed: [%s]", ady_trim(s));   /* INFO log on stderr */

    size_t n;
    char **parts = ady_split("a,b,c", ',', &n);
    printf("%zu parts\n", n);

    ady_split_free(parts, n);
    free(s);
    return 0;
}
```

Build and run:

```
gcc -std=c11 -IINCLUDE main.c SRC/addylib.c -o main
```

## Project layout

```
addylib/
├── INCLUDE/addylib.h     public header (the only file you need to include)
├── SRC/addylib.c         implementation
├── EXAMPLES/             runnable examples (hello.c, files.c)
├── TESTS/test_main.c     self-contained test suite (no framework needed)
├── BUILD/                build output (static library, executables)
├── Makefile              build / test / clean targets
├── BUILD.md              step-by-step build guide for MSYS2 UCRT64 + gcc
└── README.md             this file
```

## Building

Full Windows instructions are in **[BUILD.md](BUILD.md)**. In short, from an MSYS2 **UCRT64** shell (or any Linux/macOS shell with gcc and make):

| Command      | What it does                                              |
|--------------|-----------------------------------------------------------|
| `make`       | Builds `BUILD/libaddylib.a` and all examples              |
| `make test`  | Builds and runs the test suite (expects `N/N test ok`)    |
| `make clean` | Removes build artifacts                                   |

You can override the compiler or flags: `make CC=clang CFLAGS="-std=c11 -O3 -IINCLUDE"`.

## Using addylib in your project

**Option A - link the static library**

```
gcc -std=c11 -I/path/to/addylib/INCLUDE main.c /path/to/addylib/BUILD/libaddylib.a -o main
```

**Option B - compile the source directly** (no `make` needed)

```
gcc -std=c11 -I/path/to/addylib/INCLUDE main.c /path/to/addylib/SRC/addylib.c -o main
```

**Option C - copy two files** (`addylib.h`, `addylib.c`) into your own source tree.

In your code: `#include "addylib.h"`. The header is C++-safe (`extern "C"`).

## API reference

### Utility macros

| Macro | Description |
|-------|-------------|
| `ADY_ARRLEN(a)` | Number of elements of a static array |
| `ADY_MIN(a, b)` / `ADY_MAX(a, b)` | Smaller / larger value (arguments are evaluated twice) |
| `ADY_CLAMP(x, lo, hi)` | Restrict `x` to `[lo, hi]` |
| `ADY_SWAP(T, a, b)` | Swap two lvalues of type `T` |

### Memory

| Function | Description |
|----------|-------------|
| `void *ady_alloc(size_t n)` | Allocates `n` zeroed bytes. Aborts with a message on failure, never returns `NULL` |
| `void *ady_grow(void *p, size_t n)` | `realloc` that aborts on failure |

### Strings

| Function | Description |
|----------|-------------|
| `char *ady_dup(const char *s)` | Heap copy of `s` |
| `char *ady_fmt(const char *fmt, ...)` | `printf`-style formatting into a newly allocated string of the exact size |
| `char *ady_trim(char *s)` | Strips leading/trailing whitespace **in place**; returns `s` |
| `char *ady_lower(char *s)` / `ady_upper(char *s)` | In-place case conversion; returns `s` |
| `bool ady_starts(const char *s, const char *prefix)` | Prefix test |
| `bool ady_ends(const char *s, const char *suffix)` | Suffix test |
| `char *ady_replace(const char *s, const char *from, const char *to)` | New string with every occurrence of `from` replaced (empty `from` returns a copy) |
| `char **ady_split(const char *s, char sep, size_t *count)` | Splits on a single character; empty fields are kept (`"a,,b"` -> 3 parts) |
| `void ady_split_free(char **parts, size_t count)` | Frees the result of `ady_split` / `ady_file_lines` |
| `char *ady_join(char **parts, size_t count, const char *sep)` | Joins parts with a separator |
| `bool ady_to_int(const char *s, long *out)` | Strict base-10 parse; `false` on empty, trailing junk or overflow |
| `bool ady_to_double(const char *s, double *out)` | Strict floating-point parse |

### Dynamic array - `AdyVec`

A generic, type-agnostic growable array. It stores copies of elements of a fixed size.

```c
typedef struct { void *data; size_t len, cap, esz; } AdyVec;
```

| Function / macro | Description |
|------------------|-------------|
| `ady_vec_init(&v, sizeof(T))` | Initializes an empty vector for elements of size `sizeof(T)` |
| `ady_vec_push(&v, &elem)` | Appends a copy of `elem` (capacity doubles as needed) |
| `ady_vec_pop(&v, &out)` | Removes the last element; `out` may be `NULL`. Returns `false` if empty |
| `ady_vec_at(&v, i)` | Pointer to element `i`, or `NULL` if out of range |
| `ady_vec_clear(&v)` | Sets length to 0, keeps capacity |
| `ady_vec_free(&v)` | Releases memory; the vector can be reused after |
| `ADY_VEC_GET(T, &v, i)` | Unchecked typed access: `ADY_VEC_GET(int, &v, 3)` |

### Hash map - `AdyMap`

String keys (copied internally) mapped to `void *` values. Separate chaining, automatic rehashing at 75% load. **The map never owns the values**: free them yourself.

| Function | Description |
|----------|-------------|
| `AdyMap *ady_map_new(void)` | Creates an empty map |
| `void ady_map_free(AdyMap *m)` | Frees the map and its keys (not the values) |
| `void ady_map_set(AdyMap *m, const char *key, void *val)` | Inserts or overwrites |
| `void *ady_map_get(const AdyMap *m, const char *key)` | Value, or `NULL` if missing |
| `bool ady_map_has(const AdyMap *m, const char *key)` | Key presence (use when `NULL` is a valid value) |
| `bool ady_map_del(AdyMap *m, const char *key)` | Removes a key; `false` if absent |
| `size_t ady_map_len(const AdyMap *m)` | Number of entries |
| `void ady_map_each(const AdyMap *m, AdyMapFn fn, void *user)` | Iterates entries (unordered); callback returns `false` to stop |

Callback type: `bool (*AdyMapFn)(const char *key, void *val, void *user)`.
Do not modify the map from inside the callback.

### Files

All functions work in binary mode and return `NULL` / `false` on error.

| Function | Description |
|----------|-------------|
| `char *ady_file_read(const char *path, size_t *len)` | Reads the whole file into a NUL-terminated buffer; `len` may be `NULL` |
| `bool ady_file_write(const char *path, const char *data, size_t len)` | Creates / overwrites a file |
| `bool ady_file_append(const char *path, const char *data, size_t len)` | Appends to a file |
| `bool ady_file_exists(const char *path)` | Checks that the file can be opened for reading |
| `char **ady_file_lines(const char *path, size_t *count)` | Splits a file into lines, handling both `\n` and `\r\n` |

### Logging

Messages go to `stderr` as `HH:MM:SS [LEVEL] file:line: message`.

| Item | Description |
|------|-------------|
| `AdyLevel` | `ADY_DEBUG`, `ADY_INFO`, `ADY_WARN`, `ADY_ERROR`, `ADY_OFF` |
| `ady_log_level(AdyLevel min)` | Minimum level printed (default `ADY_INFO`); `ADY_OFF` silences everything |
| `ady_debug(...)`, `ady_info(...)`, `ady_warn(...)`, `ady_error(...)` | `printf`-style macros that add file and line automatically |

### Time, random and hashing

| Function | Description |
|----------|-------------|
| `uint64_t ady_now_ms(void)` | Wall-clock time in milliseconds (good for measuring durations) |
| `void ady_sleep_ms(unsigned ms)` | Portable sleep (Windows `Sleep` / POSIX `nanosleep`) |
| `void ady_seed(uint64_t seed)` | Seeds the RNG; `0` seeds from the current time. Without a call, it self-seeds on first use |
| `uint32_t ady_rand(void)` | Random 32-bit value (xorshift64*) |
| `int ady_rand_range(int lo, int hi)` | Random integer in `[lo, hi]` inclusive (bounds are swapped if reversed) |
| `double ady_rand_double(void)` | Random double in `[0, 1)` |
| `uint64_t ady_hash(const void *data, size_t len)` | 64-bit FNV-1a hash |

> The RNG is fast and good for games, simulations and tests. It is **not** cryptographically secure.

## Usage examples

**Word frequency counter (map + split + file)**

```c
size_t n;
char **lines = ady_file_lines("input.txt", &n);
AdyMap *freq = ady_map_new();
for (size_t i = 0; i < n; i++) {
    size_t wc; char **w = ady_split(lines[i], ' ', &wc);
    for (size_t j = 0; j < wc; j++) {
        if (!*w[j]) continue;
        long c = (long)(intptr_t)ady_map_get(freq, w[j]);
        ady_map_set(freq, w[j], (void *)(intptr_t)(c + 1));  /* store ints as pointers */
    }
    ady_split_free(w, wc);
}
ady_map_free(freq);
ady_split_free(lines, n);
```

**Dynamic array of structs**

```c
typedef struct { int id; double score; } Player;

AdyVec players; ady_vec_init(&players, sizeof(Player));
Player p = { 1, 9.5 };
ady_vec_push(&players, &p);
printf("%f\n", ADY_VEC_GET(Player, &players, 0).score);
ady_vec_free(&players);
```

**Safe number parsing**

```c
long port;
if (!ady_to_int(argv[1], &port)) { ady_error("invalid port: %s", argv[1]); return 1; }
```

**Timing a section of code**

```c
uint64_t t0 = ady_now_ms();
heavy_work();
ady_info("took %llu ms", (unsigned long long)(ady_now_ms() - t0));
```

More complete programs are in `EXAMPLES/` (`BUILD/hello`, `BUILD/files` after `make`).

## Memory ownership rules

| Returned by | Release with |
|-------------|--------------|
| `ady_alloc`, `ady_grow`, `ady_dup`, `ady_fmt`, `ady_replace`, `ady_join`, `ady_file_read` | `free()` |
| `ady_split`, `ady_file_lines` | `ady_split_free(parts, count)` |
| `ady_vec_init` (after use) | `ady_vec_free()` |
| `ady_map_new` | `ady_map_free()` (values are yours to free) |

`ady_trim`, `ady_lower` and `ady_upper` modify their argument in place, so pass a writable buffer, not a string literal.

## Design notes and limitations

- **Fail-fast allocation**: out-of-memory aborts the program with a message instead of returning `NULL`. This keeps application code short; if you need graceful recovery, wrap or replace `ady_alloc` / `ady_grow`.
- **Not thread-safe**: the RNG state and the log level are global.
- **Strings are byte strings**: case conversion and trimming use the C locale's `ctype` functions and are not Unicode-aware.
- **`ady_split`** splits on a single character, not on strings or regular expressions.
- **Map iteration order** is unspecified.
- **`ADY_MIN` / `ADY_MAX` / `ADY_CLAMP`** evaluate their arguments more than once; avoid side effects like `i++`.

## Troubleshooting

- `gcc: command not found` on Windows - you are in the wrong MSYS2 shell; open **MSYS2 UCRT64**.
- `make: command not found` - install it with `pacman -S make` (see [BUILD.md](BUILD.md)).
- `undefined reference to ady_...` - add `BUILD/libaddylib.a` (or `SRC/addylib.c`) to your link command, **after** your own source files.
- Examples cannot find `BUILD/demo.txt` - run them from the project root, since paths are relative.

## License

MIT License. You are free to use, modify and distribute this library, including in commercial projects, provided the copyright notice is kept.
