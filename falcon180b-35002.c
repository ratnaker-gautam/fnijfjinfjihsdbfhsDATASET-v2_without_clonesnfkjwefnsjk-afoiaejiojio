//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wordCounts[i].count = 0;
        strcpy(wordCounts[i].word, "");
    }
}

void addWord(WordCount* wordCounts, char* word) {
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

void printWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wordCounts[i].word, "")!= 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    WordCount wordCounts[MAX_WORDS];
    initializeWordCounts(wordCounts);

    char word[MAX_WORD_LENGTH];
    while (fscanf(file, "%s", word)!= EOF) {
        addWord(wordCounts, word);
    }

    fclose(file);

    printWordCounts(wordCounts);

    return 0;
}