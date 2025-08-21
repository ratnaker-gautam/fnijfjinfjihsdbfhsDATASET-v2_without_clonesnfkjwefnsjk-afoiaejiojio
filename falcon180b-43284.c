//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

void initWordCounts(WordCount* counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        counts[i].count = 0;
    }
}

void addWord(WordCount* counts, char* word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (counts[i].count == 0 && strcmp(word, counts[i].word) == 0) {
            strcpy(counts[i].word, word);
            counts[i].count = 1;
            return;
        }
    }
}

void printWordCounts(WordCount* counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (counts[i].count > 0) {
            printf("%s: %d\n", counts[i].word, counts[i].count);
        }
    }
}

int main() {
    char input[MAX_WORD_LEN];
    WordCount counts[MAX_WORDS];
    initWordCounts(counts);

    printf("Enter text to analyze:\n");
    fgets(input, MAX_WORD_LEN, stdin);

    char* word = strtok(input, " ");
    while (word!= NULL) {
        addWord(counts, word);
        word = strtok(NULL, " ");
    }

    printf("Word counts:\n");
    printWordCounts(counts);

    return 0;
}