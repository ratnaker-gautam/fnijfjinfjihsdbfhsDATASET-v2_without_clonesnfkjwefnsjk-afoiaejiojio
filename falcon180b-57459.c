//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wordCounts[i].count = 0;
        strcpy(wordCounts[i].word, "");
    }
}

void addWord(WordCount *wordCounts, char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wordCounts[i].word, "") == 0) {
            strcpy(wordCounts[i].word, word);
            wordCounts[i].count = 1;
            return;
        }
    }
}

void printWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wordCounts[i].word, "")!= 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    FILE *file;
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];

    initializeWordCounts(wordCounts);

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fscanf(file, "%s", word)!= EOF) {
        if (strlen(word) > MAX_WORD_LENGTH) {
            printf("Error: word is too long.\n");
            exit(1);
        }
        addWord(wordCounts, word);
    }

    fclose(file);

    printWordCounts(wordCounts);

    return 0;
}