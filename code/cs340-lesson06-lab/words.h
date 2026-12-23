/* A small table of words and how often each one appeared. */
#ifndef WORDS_H
#define WORDS_H

#define MAX_WORDS 100
#define WORD_SIZE 16            /* bytes for one word, with its '\0' */

struct entry {
    char word[WORD_SIZE];
    int count;
};

struct table {
    int used;                   /* entries[0..used-1] are in use */
    struct entry entries[MAX_WORDS];
};

/* Count one more appearance of word. */
void add_word(struct table *t, const char *word);

#endif
