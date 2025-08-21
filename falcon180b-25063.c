//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} Word;

void add_word(Word *words, int nwords, char *word) {
    int i;
    for (i = 0; i < nwords; i++) {
        if (strcmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    if (nwords >= MAX_WORDS) {
        printf("Error: Too many words\n");
        exit(1);
    }
    strcpy(words[nwords].word, word);
    words[nwords].count = 1;
    nwords++;
}

void read_words(Word *words, int *nwords) {
    char word[MAX_WORD_LEN];
    while (fgets(word, MAX_WORD_LEN, stdin)!= NULL) {
        int len = strlen(word);
        if (len > 0 && word[len - 1] == '\n') {
            word[--len] = '\0';
        }
        add_word(words, *nwords, word);
    }
}

void sort_words(Word *words, int nwords) {
    qsort(words, nwords, sizeof(Word), (int (*)(const void *, const void *)) strcmp);
}

void print_words(Word *words, int nwords) {
    int i;
    for (i = 0; i < nwords; i++) {
        printf("%s %d\n", words[i].word, words[i].count);
    }
}

int main() {
    Word words[MAX_WORDS];
    int nwords = 0;
    read_words(words, &nwords);
    sort_words(words, nwords);
    print_words(words, nwords);
    return 0;
}