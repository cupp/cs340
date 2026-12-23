/* The word table. See words.h. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "words.h"

/* Return the index of word in the table, or -1 if it isn't there. */
static int find(const struct table *t, const char *word) {
    for (int i = 0; i < t->used; i++)
        if (strcmp(t->entries[i].word, word) == 0)
            return i;
    return -1;
}

/* Append word with a count of 0, and return its index. */
static int new_entry(struct table *t, const char *word) {
    if (t->used == MAX_WORDS) {
        fprintf(stderr, "too many different words\n");
        exit(1);
    }
    struct entry *e = &t->entries[t->used];
    e->count = 0;
    int i = 0;
    while (word[i] != '\0') {
        e->word[i] = word[i];
        i++;
    }
    e->word[i] = '\0';
    t->used++;
    return t->used - 1;
}

void add_word(struct table *t, const char *word) {
    int i = find(t, word);
    if (i == -1)
        i = new_entry(t, word);
    t->entries[i].count++;
}
