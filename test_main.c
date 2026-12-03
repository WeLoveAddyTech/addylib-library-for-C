#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "addylib.h"

static int fails = 0, total = 0;
#define CHECK(c) do { total++; if (!(c)) { fails++; printf("FAIL %s:%d  %s\n", __FILE__, __LINE__, #c); } } while (0)

static void t_str(void) {
    char *s = ady_dup("  Ciao  "); CHECK(strcmp(ady_trim(s), "Ciao") == 0);
    CHECK(strcmp(ady_upper(s), "CIAO") == 0); CHECK(strcmp(ady_lower(s), "ciao") == 0); free(s);
    CHECK(ady_starts("addylib", "addy")); CHECK(!ady_starts("ad", "addy"));
    CHECK(ady_ends("addylib", "lib")); CHECK(!ady_ends("b", "lib"));
    char *r = ady_replace("a-b-c", "-", "<>"); CHECK(strcmp(r, "a<>b<>c") == 0); free(r);
    char *f = ady_fmt("%d-%s", 7, "x"); CHECK(strcmp(f, "7-x") == 0); free(f);
    size_t n; char **p = ady_split("a,,b", ',', &n);
    CHECK(n == 3 && p[1][0] == 0 && strcmp(p[2], "b") == 0);
    char *j = ady_join(p, n, "+"); CHECK(strcmp(j, "a++b") == 0);
    free(j); ady_split_free(p, n);
    long v; double d;
    CHECK(ady_to_int("-42", &v) && v == -42); CHECK(!ady_to_int("4x", &v)); CHECK(!ady_to_int("", &v));
    CHECK(ady_to_double("2.5", &d) && d == 2.5);
}
static void t_vec(void) {
    AdyVec v; ady_vec_init(&v, sizeof(int));
    for (int i = 0; i < 100; i++) ady_vec_push(&v, &i);
    CHECK(v.len == 100 && ADY_VEC_GET(int, &v, 99) == 99);
    int x; CHECK(ady_vec_pop(&v, &x) && x == 99 && v.len == 99);
    CHECK(ady_vec_at(&v, 500) == NULL);
    ady_vec_free(&v); CHECK(!ady_vec_pop(&v, NULL));
}
static void t_map(void) {
    AdyMap *m = ady_map_new(); char buf[16];
    for (int i = 0; i < 1000; i++) { sprintf(buf, "k%d", i); ady_map_set(m, buf, (void *)(intptr_t)(i + 1)); }
    CHECK(ady_map_len(m) == 1000); CHECK((intptr_t)ady_map_get(m, "k500") == 501);
    ady_map_set(m, "k500", (void *)(intptr_t)9); CHECK(ady_map_len(m) == 1000 && (intptr_t)ady_map_get(m, "k500") == 9);
    CHECK(ady_map_del(m, "k1") && !ady_map_has(m, "k1") && !ady_map_del(m, "k1"));
    CHECK(ady_map_len(m) == 999); ady_map_free(m);
}
static void t_file(void) {
    const char *p = "BUILD/_t.txt";
    CHECK(ady_file_write(p, "a\r\nb", 4)); CHECK(ady_file_exists(p));
    size_t n; char **l = ady_file_lines(p, &n); CHECK(n == 2 && strcmp(l[0], "a") == 0); ady_split_free(l, n);
    char *c = ady_file_read(p, &n); CHECK(n == 4); free(c);
    remove(p); CHECK(!ady_file_exists(p)); CHECK(ady_file_read(p, NULL) == NULL);
}
static void t_misc(void) {
    ady_seed(1); for (int i = 0; i < 1000; i++) { int r = ady_rand_range(3, 5); CHECK(r >= 3 && r <= 5); }
    double d = ady_rand_double(); CHECK(d >= 0 && d < 1);
    CHECK(ady_hash("a", 1) != ady_hash("b", 1)); CHECK(ADY_CLAMP(15, 0, 10) == 10);
    uint64_t t = ady_now_ms(); ady_sleep_ms(20); CHECK(ady_now_ms() - t >= 15);
}
int main(void) {
    t_str(); t_vec(); t_map(); t_file(); t_misc();
    printf("%d/%d test ok\n", total - fails, total);
    return fails ? 1 : 0;
}
