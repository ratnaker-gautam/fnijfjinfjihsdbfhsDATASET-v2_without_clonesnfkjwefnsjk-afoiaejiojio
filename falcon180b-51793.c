//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 50

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordFrequency;

void initWords(WordFrequency words[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = '\0';
        words[i].count = 0;
    }
}

void readWords(FILE *file, WordFrequency words[MAX_WORDS]) {
    char word[MAX_WORD_LEN];
    while (fscanf(file, "%s", word)!= EOF) {
        int len = strlen(word);
        if (len >= MAX_WORD_LEN) {
            printf("Warning: Word '%s' is too long and will be truncated.\n", word);
            len = MAX_WORD_LEN - 1;
        }
        strncpy(words[len].word, word, MAX_WORD_LEN);
        words[len].count++;
    }
}

void printWords(WordFrequency words[MAX_WORDS]) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (words[i].word[0]!= '\0') {
            printf("%s: %d\n", words[i].word, words[i].count);
        }
    }
}

int main() {
    WordFrequency words[MAX_WORDS];
    initWords(words);

    FILE *file;
    if ((file = fopen("input.txt", "r")) == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    readWords(file, words);
    fclose(file);

    printWords(words);

    return 0;
}