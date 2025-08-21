//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void init_word_counts(WordCount* counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        counts[i].count = 0;
    }
}

void add_word(WordCount* counts, char* word) {
    int len = strlen(word);
    if (len > MAX_WORD_LENGTH) {
        len = MAX_WORD_LENGTH;
    }

    for (int i = 0; i < MAX_WORDS; i++) {
        if (counts[i].count == 0 || strcasecmp(counts[i].word, word)!= 0) {
            strncpy(counts[i].word, word, len);
            counts[i].count++;
            return;
        }
    }
}

void print_word_counts(WordCount* counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (counts[i].count > 0) {
            printf("%s: %d\n", counts[i].word, counts[i].count);
        }
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    WordCount counts[MAX_WORDS];

    init_word_counts(counts);

    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char* word = strtok(input, ",.?!;:");
        while (word!= NULL) {
            add_word(counts, word);
            word = strtok(NULL, ",.?!;:");
        }
    }

    print_word_counts(counts);

    return 0;
}