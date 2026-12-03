#include <stdio.h>
#include <stdlib.h>
#include "addylib.h"

static bool print_kv(const char *k, void *v, void *u) {
    (void)u; printf("  %s -> %ld\n", k, (long)(intptr_t)v); return true;
}

int main(void) {
    ady_info("addylib %s", ADDY_VERSION);

    char *s = ady_fmt("   Ciao, %s!   ", "mondo");
    printf("[%s]\n", ady_trim(s));
    char *r = ady_replace(s, "mondo", "Addy");
    printf("%s\n", r);

    size_t n; char **w = ady_split("mele,pere,kiwi", ',', &n);
    char *j = ady_join(w, n, " | ");
    printf("%zu parti: %s\n", n, j);

    AdyVec v; ady_vec_init(&v, sizeof(int));
    for (int i = 1; i <= 5; i++) { int sq = i * i; ady_vec_push(&v, &sq); }
    for (size_t i = 0; i < v.len; i++) printf("%d ", ADY_VEC_GET(int, &v, i));
    puts("");

    AdyMap *m = ady_map_new();
    ady_map_set(m, "uno", (void *)(intptr_t)1);
    ady_map_set(m, "due", (void *)(intptr_t)2);
    ady_map_each(m, print_kv, NULL);

    ady_seed(42);
    printf("dado: %d\n", ady_rand_range(1, 6));

    ady_map_free(m); ady_vec_free(&v);
    free(j); ady_split_free(w, n); free(r); free(s);
    return 0;
}
