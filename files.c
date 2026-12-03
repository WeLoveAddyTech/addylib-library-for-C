#include <stdio.h>
#include <stdlib.h>
#include "addylib.h"

int main(void) {
    const char *txt = "riga uno\r\nriga due\nriga tre";
    ady_file_write("BUILD/demo.txt", txt, 27);
    ady_file_append("BUILD/demo.txt", "\nriga quattro", 13);
    size_t n; char **l = ady_file_lines("BUILD/demo.txt", &n);
    if (!l) { ady_error("lettura fallita"); return 1; }
    for (size_t i = 0; i < n; i++) printf("%zu: %s\n", i + 1, l[i]);
    ady_split_free(l, n);
    uint64_t t = ady_now_ms(); ady_sleep_ms(50);
    printf("trascorsi ~%llu ms\n", (unsigned long long)(ady_now_ms() - t));
    return 0;
}
