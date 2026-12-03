/* addylib.h - piccola libreria C11 di utilita' quotidiane (stringhe, vettori,
 * hashmap, file, log, tempo, random). Prefisso: ady_ / Ady / ADY_ */
#ifndef ADDYLIB_H
#define ADDYLIB_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#define ADDY_VERSION "1.0.0"

/* ---------- macro utili ---------- */
#define ADY_ARRLEN(a)        (sizeof(a) / sizeof((a)[0]))
#define ADY_MIN(a, b)        ((a) < (b) ? (a) : (b))
#define ADY_MAX(a, b)        ((a) > (b) ? (a) : (b))
#define ADY_CLAMP(x, lo, hi) ADY_MIN(ADY_MAX((x), (lo)), (hi))
#define ADY_SWAP(T, a, b)    do { T _t = (a); (a) = (b); (b) = _t; } while (0)

/* ---------- memoria (terminano il programma se falliscono) ---------- */
void *ady_alloc(size_t n);                 /* memoria azzerata */
void *ady_grow(void *p, size_t n);         /* realloc sicura   */

/* ---------- stringhe ---------- */
char  *ady_dup(const char *s);
char  *ady_fmt(const char *fmt, ...);      /* sprintf che alloca; free() dopo */
char  *ady_trim(char *s);                  /* in place, ritorna s */
char  *ady_lower(char *s);
char  *ady_upper(char *s);
bool   ady_starts(const char *s, const char *prefix);
bool   ady_ends(const char *s, const char *suffix);
char  *ady_replace(const char *s, const char *from, const char *to);
char **ady_split(const char *s, char sep, size_t *count);
void   ady_split_free(char **parts, size_t count);
char  *ady_join(char **parts, size_t count, const char *sep);
bool   ady_to_int(const char *s, long *out);      /* false se non valido */
bool   ady_to_double(const char *s, double *out);

/* ---------- vettore dinamico generico ---------- */
typedef struct { void *data; size_t len, cap, esz; } AdyVec;

void   ady_vec_init(AdyVec *v, size_t elem_size);
void   ady_vec_push(AdyVec *v, const void *elem);
bool   ady_vec_pop(AdyVec *v, void *out);         /* out puo' essere NULL */
void  *ady_vec_at(const AdyVec *v, size_t i);     /* NULL se fuori range */
void   ady_vec_clear(AdyVec *v);
void   ady_vec_free(AdyVec *v);
#define ADY_VEC_GET(T, v, i) (((T *)(v)->data)[i])

/* ---------- hashmap string -> void* (le chiavi vengono copiate) ---------- */
typedef struct AdyMap AdyMap;
typedef bool (*AdyMapFn)(const char *key, void *val, void *user); /* false = stop */

AdyMap *ady_map_new(void);
void    ady_map_free(AdyMap *m);
void    ady_map_set(AdyMap *m, const char *key, void *val);
void   *ady_map_get(const AdyMap *m, const char *key);  /* NULL se assente */
bool    ady_map_has(const AdyMap *m, const char *key);
bool    ady_map_del(AdyMap *m, const char *key);
size_t  ady_map_len(const AdyMap *m);
void    ady_map_each(const AdyMap *m, AdyMapFn fn, void *user);

/* ---------- file ---------- */
char  *ady_file_read(const char *path, size_t *len);     /* free() dopo */
bool   ady_file_write(const char *path, const char *data, size_t len);
bool   ady_file_append(const char *path, const char *data, size_t len);
bool   ady_file_exists(const char *path);
char **ady_file_lines(const char *path, size_t *count);  /* ady_split_free */

/* ---------- log ---------- */
typedef enum { ADY_DEBUG, ADY_INFO, ADY_WARN, ADY_ERROR, ADY_OFF } AdyLevel;
void ady_log_level(AdyLevel min);
void ady_log(AdyLevel lvl, const char *file, int line, const char *fmt, ...);
#define ady_debug(...) ady_log(ADY_DEBUG, __FILE__, __LINE__, __VA_ARGS__)
#define ady_info(...)  ady_log(ADY_INFO,  __FILE__, __LINE__, __VA_ARGS__)
#define ady_warn(...)  ady_log(ADY_WARN,  __FILE__, __LINE__, __VA_ARGS__)
#define ady_error(...) ady_log(ADY_ERROR, __FILE__, __LINE__, __VA_ARGS__)

/* ---------- tempo e random ---------- */
uint64_t ady_now_ms(void);
void     ady_sleep_ms(unsigned ms);
void     ady_seed(uint64_t seed);                /* 0 = seed dal tempo */
uint32_t ady_rand(void);
int      ady_rand_range(int lo, int hi);         /* inclusivo */
double   ady_rand_double(void);                  /* [0,1) */
uint64_t ady_hash(const void *data, size_t len); /* FNV-1a 64 bit */

#ifdef __cplusplus
}
#endif
#endif /* ADDYLIB_H */
