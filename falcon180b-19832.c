//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void init_word_counts(WordCount counts[]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        counts[i].count = 0;
        counts[i].word[0] = '\0';
    }
}

void add_word(WordCount counts[], char* word) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(counts[i].word, word) == 0) {
            counts[i].count++;
            return;
        }
    }
    if (strlen(word) >= MAX_WORD_LENGTH) {
        printf("Error: Word '%s' is too long.\n", word);
        exit(1);
    }
    strcpy(counts[i].word, word);
    counts[i].count = 1;
}

void print_word_counts(WordCount counts[]) {
    printf("Word Counts:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (counts[i].count > 0) {
            printf("%s: %d\n", counts[i].word, counts[i].count);
        }
    }
}

int main() {
    WordCount counts[MAX_WORDS];
    init_word_counts(counts);
    char word[MAX_WORD_LENGTH];
    while (fgets(word, MAX_WORD_LENGTH, stdin)!= NULL) {
        add_word(counts, word);
    }
    print_word_counts(counts);
    return 0;
}