#define _POSIX_C_SOURCE 200809L
#include "addylib.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>
#include <errno.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

/* ---------- memoria ---------- */
void *ady_alloc(size_t n) {
    void *p = calloc(1, n ? n : 1);
    if (!p) { fputs("addylib: memoria esaurita\n", stderr); abort(); }
    return p;
}
void *ady_grow(void *p, size_t n) {
    p = realloc(p, n ? n : 1);
    if (!p) { fputs("addylib: memoria esaurita\n", stderr); abort(); }
    return p;
}

/* ---------- stringhe ---------- */
char *ady_dup(const char *s) {
    size_t n = strlen(s) + 1;
    return memcpy(ady_alloc(n), s, n);
}
char *ady_fmt(const char *fmt, ...) {
    va_list a, b; va_start(a, fmt); va_copy(b, a);
    int n = vsnprintf(NULL, 0, fmt, a); va_end(a);
    char *s = ady_alloc((size_t)(n < 0 ? 0 : n) + 1);
    if (n > 0) vsnprintf(s, (size_t)n + 1, fmt, b);
    va_end(b);
    return s;
}
char *ady_trim(char *s) {
    char *st = s; while (isspace((unsigned char)*st)) st++;
    size_t n = strlen(st);
    while (n && isspace((unsigned char)st[n - 1])) n--;
    memmove(s, st, n); s[n] = 0;
    return s;
}
char *ady_lower(char *s) { for (char *p = s; *p; p++) *p = (char)tolower((unsigned char)*p); return s; }
char *ady_upper(char *s) { for (char *p = s; *p; p++) *p = (char)toupper((unsigned char)*p); return s; }
bool ady_starts(const char *s, const char *p) { return strncmp(s, p, strlen(p)) == 0; }
bool ady_ends(const char *s, const char *x) {
    size_t a = strlen(s), b = strlen(x);
    return b <= a && memcmp(s + a - b, x, b) == 0;
}
char *ady_replace(const char *s, const char *from, const char *to) {
    size_t fl = strlen(from), tl = strlen(to), cnt = 0;
    if (!fl) return ady_dup(s);
    for (const char *p = s; (p = strstr(p, from)); p += fl) cnt++;
    char *out = ady_alloc(strlen(s) + cnt * (tl > fl ? tl - fl : 0) + 1), *w = out;
    const char *p;
    while ((p = strstr(s, from))) {
        memcpy(w, s, (size_t)(p - s)); w += p - s;
        memcpy(w, to, tl); w += tl; s = p + fl;
    }
    strcpy(w, s);
    return out;
}
char **ady_split(const char *s, char sep, size_t *count) {
    size_t n = 1;
    for (const char *p = s; *p; p++) if (*p == sep) n++;
    char **v = ady_alloc(n * sizeof *v);
    size_t i = 0; const char *st = s;
    for (const char *p = s;; p++) {
        if (*p == sep || !*p) {
            size_t l = (size_t)(p - st);
            v[i] = memcpy(ady_alloc(l + 1), st, l); i++; st = p + 1;
            if (!*p) break;
        }
    }
    if (count) *count = n;
    return v;
}
void ady_split_free(char **v, size_t n) {
    if (!v) return;
    for (size_t i = 0; i < n; i++) free(v[i]);
    free(v);
}
char *ady_join(char **v, size_t n, const char *sep) {
    size_t sl = strlen(sep), tot = 1;
    for (size_t i = 0; i < n; i++) tot += strlen(v[i]) + (i ? sl : 0);
    char *out = ady_alloc(tot), *w = out;
    for (size_t i = 0; i < n; i++) {
        if (i) { memcpy(w, sep, sl); w += sl; }
        size_t l = strlen(v[i]); memcpy(w, v[i], l); w += l;
    }
    return out;
}
bool ady_to_int(const char *s, long *out) {
    char *e; errno = 0;
    long v = strtol(s, &e, 10);
    if (e == s || *e || errno) return false;
    if (out) *out = v;
    return true;
}
bool ady_to_double(const char *s, double *out) {
    char *e; errno = 0;
    double v = strtod(s, &e);
    if (e == s || *e || errno) return false;
    if (out) *out = v;
    return true;
}

/* ---------- vettore ---------- */
void ady_vec_init(AdyVec *v, size_t esz) { v->data = NULL; v->len = v->cap = 0; v->esz = esz; }
void ady_vec_push(AdyVec *v, const void *e) {
    if (v->len == v->cap) {
        v->cap = v->cap ? v->cap * 2 : 8;
        v->data = ady_grow(v->data, v->cap * v->esz);
    }
    memcpy((char *)v->data + v->len * v->esz, e, v->esz);
    v->len++;
}
bool ady_vec_pop(AdyVec *v, void *out) {
    if (!v->len) return false;
    v->len--;
    if (out) memcpy(out, (char *)v->data + v->len * v->esz, v->esz);
    return true;
}
void *ady_vec_at(const AdyVec *v, size_t i) {
    return i < v->len ? (char *)v->data + i * v->esz : NULL;
}
void ady_vec_clear(AdyVec *v) { v->len = 0; }
void ady_vec_free(AdyVec *v) { free(v->data); ady_vec_init(v, v->esz); }

/* ---------- hash e hashmap ---------- */
uint64_t ady_hash(const void *d, size_t n) {
    const unsigned char *p = d; uint64_t h = 1469598103934665603ULL;
    while (n--) { h ^= *p++; h *= 1099511628211ULL; }
    return h;
}
typedef struct AdyNode { char *key; void *val; uint64_t h; struct AdyNode *next; } AdyNode;
struct AdyMap { AdyNode **b; size_t nb, len; };

AdyMap *ady_map_new(void) {
    AdyMap *m = ady_alloc(sizeof *m);
    m->nb = 16; m->b = ady_alloc(m->nb * sizeof *m->b);
    return m;
}
void ady_map_free(AdyMap *m) {
    if (!m) return;
    for (size_t i = 0; i < m->nb; i++)
        for (AdyNode *n = m->b[i], *x; n; n = x) { x = n->next; free(n->key); free(n); }
    free(m->b); free(m);
}
static AdyNode *map_find(const AdyMap *m, const char *k, uint64_t h) {
    for (AdyNode *n = m->b[h % m->nb]; n; n = n->next)
        if (n->h == h && strcmp(n->key, k) == 0) return n;
    return NULL;
}
static void map_rehash(AdyMap *m) {
    size_t nn = m->nb * 2; AdyNode **nb = ady_alloc(nn * sizeof *nb);
    for (size_t i = 0; i < m->nb; i++)
        for (AdyNode *n = m->b[i], *x; n; n = x) { x = n->next; n->next = nb[n->h % nn]; nb[n->h % nn] = n; }
    free(m->b); m->b = nb; m->nb = nn;
}
void ady_map_set(AdyMap *m, const char *k, void *v) {
    uint64_t h = ady_hash(k, strlen(k));
    AdyNode *n = map_find(m, k, h);
    if (n) { n->val = v; return; }
    if (m->len * 4 >= m->nb * 3) map_rehash(m);
    n = ady_alloc(sizeof *n);
    n->key = ady_dup(k); n->val = v; n->h = h;
    n->next = m->b[h % m->nb]; m->b[h % m->nb] = n; m->len++;
}
void *ady_map_get(const AdyMap *m, const char *k) {
    AdyNode *n = map_find(m, k, ady_hash(k, strlen(k)));
    return n ? n->val : NULL;
}
bool ady_map_has(const AdyMap *m, const char *k) { return map_find(m, k, ady_hash(k, strlen(k))) != NULL; }
bool ady_map_del(AdyMap *m, const char *k) {
    uint64_t h = ady_hash(k, strlen(k));
    for (AdyNode **pp = &m->b[h % m->nb]; *pp; pp = &(*pp)->next) {
        AdyNode *n = *pp;
        if (n->h == h && strcmp(n->key, k) == 0) { *pp = n->next; free(n->key); free(n); m->len--; return true; }
    }
    return false;
}
size_t ady_map_len(const AdyMap *m) { return m->len; }
void ady_map_each(const AdyMap *m, AdyMapFn fn, void *u) {
    for (size_t i = 0; i < m->nb; i++)
        for (AdyNode *n = m->b[i]; n; n = n->next)
            if (!fn(n->key, n->val, u)) return;
}

/* ---------- file ---------- */
char *ady_file_read(const char *path, size_t *len) {
    FILE *f = fopen(path, "rb"); if (!f) return NULL;
    size_t cap = 4096, n = 0; char *buf = ady_alloc(cap + 1);
    for (;;) {
        n += fread(buf + n, 1, cap - n, f);
        if (n < cap) break;
        cap *= 2; buf = ady_grow(buf, cap + 1);
    }
    fclose(f); buf[n] = 0;
    if (len) *len = n;
    return buf;
}
static bool file_put(const char *path, const char *mode, const char *d, size_t n) {
    FILE *f = fopen(path, mode); if (!f) return false;
    bool ok = fwrite(d, 1, n, f) == n;
    return fclose(f) == 0 && ok;
}
bool ady_file_write(const char *p, const char *d, size_t n)  { return file_put(p, "wb", d, n); }
bool ady_file_append(const char *p, const char *d, size_t n) { return file_put(p, "ab", d, n); }
bool ady_file_exists(const char *path) { FILE *f = fopen(path, "rb"); if (f) fclose(f); return f != NULL; }
char **ady_file_lines(const char *path, size_t *count) {
    char *txt = ady_file_read(path, NULL); if (!txt) return NULL;
    char **v = ady_split(txt, '\n', count); free(txt);
    for (size_t i = 0; i < *count; i++) {
        size_t l = strlen(v[i]); if (l && v[i][l - 1] == '\r') v[i][l - 1] = 0;
    }
    return v;
}

/* ---------- log ---------- */
static AdyLevel g_lvl = ADY_INFO;
void ady_log_level(AdyLevel m) { g_lvl = m; }
void ady_log(AdyLevel l, const char *file, int line, const char *fmt, ...) {
    static const char *nm[] = { "DEBUG", "INFO", "WARN", "ERROR" };
    if (l < g_lvl || l >= ADY_OFF) return;
    time_t t = time(NULL); char ts[16]; strftime(ts, sizeof ts, "%H:%M:%S", localtime(&t));
    fprintf(stderr, "%s [%-5s] %s:%d: ", ts, nm[l], file, line);
    va_list a; va_start(a, fmt); vfprintf(stderr, fmt, a); va_end(a);
    fputc('\n', stderr);
}

/* ---------- tempo e random ---------- */
uint64_t ady_now_ms(void) {
    struct timespec ts; timespec_get(&ts, TIME_UTC);
    return (uint64_t)ts.tv_sec * 1000u + (uint64_t)ts.tv_nsec / 1000000u;
}
void ady_sleep_ms(unsigned ms) {
#ifdef _WIN32
    Sleep(ms);
#else
    { struct timespec r = { ms / 1000, (long)(ms % 1000) * 1000000L }; nanosleep(&r, NULL); }
#endif
}
static uint64_t g_rng = 0;
void ady_seed(uint64_t s) {
    if (!s) { struct timespec ts; timespec_get(&ts, TIME_UTC); s = (uint64_t)ts.tv_nsec ^ ((uint64_t)ts.tv_sec << 20); }
    g_rng = s ? s : 88172645463325252ULL;
}
uint32_t ady_rand(void) { /* xorshift64* */
    if (!g_rng) ady_seed(0);
    g_rng ^= g_rng >> 12; g_rng ^= g_rng << 25; g_rng ^= g_rng >> 27;
    return (uint32_t)((g_rng * 2685821657736338717ULL) >> 32);
}
int ady_rand_range(int lo, int hi) {
    if (hi < lo) ADY_SWAP(int, lo, hi);
    return lo + (int)(ady_rand() % (uint32_t)(hi - lo + 1));
}
double ady_rand_double(void) { return ady_rand() / 4294967296.0; }
