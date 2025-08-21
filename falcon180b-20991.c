//Falcon-180B DATASET v1.0 Category: Movie Rating System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

typedef struct {
    char *word;
    int count;
} WordCount;

void InitializeWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wordCounts[i].word = (char *)malloc(MAX_WORD_LENGTH * sizeof(char));
        wordCounts[i].count = 0;
    }
}

void FreeWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        free(wordCounts[i].word);
    }
}

void IncrementWordCount(WordCount *wordCounts, char *word) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    wordCounts[MAX_WORDS - 1].word = (char *)malloc(strlen(word) + 1);
    strcpy(wordCounts[MAX_WORDS - 1].word, word);
    wordCounts[MAX_WORDS - 1].count = 1;
}

void PrintWordCounts(WordCount *wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char *word;
    WordCount wordCounts[MAX_WORDS];
    InitializeWordCounts(wordCounts);
    int rating = 0;
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        word = strtok(input, ",.!?;:");
        while (word!= NULL) {
            IncrementWordCount(wordCounts, word);
            word = strtok(NULL, ",.!?;:");
        }
    }
    PrintWordCounts(wordCounts);
    return 0;
}