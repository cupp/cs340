/* tally FILE: count how often each word appears in FILE. */
#include <stdio.h>

#include "words.h"

struct table table;             /* a global, so it starts as all zeros */

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "usage: tally FILE\n");
        return 2;
    }
    FILE *in = fopen(argv[1], "r");
    char word[100];
    while (fscanf(in, "%99s", word) == 1)
        add_word(&table, word);
    fclose(in);

    for (int i = 0; i < table.used; i++)
        printf("%5d %s\n", table.entries[i].count, table.entries[i].word);
    return 0;
}
