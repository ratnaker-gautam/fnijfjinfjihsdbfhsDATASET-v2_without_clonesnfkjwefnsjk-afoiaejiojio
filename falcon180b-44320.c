//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>
#include <limits.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100
#define MIN_WORD_LENGTH 3

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        wordCounts[i].word[0] = '\0';
        wordCounts[i].count = 0;
    }
}

void addWord(WordCount* wordCounts, char* word) {
    int length = strlen(word);
    if (length >= MIN_WORD_LENGTH && length <= MAX_WORD_LENGTH) {
        for (int i = 0; i < MAX_WORDS; i++) {
            if (strcmp(wordCounts[i].word, word) == 0) {
                wordCounts[i].count++;
                return;
            }
        }
        strncpy(wordCounts[MAX_WORDS - 1].word, word, MAX_WORD_LENGTH);
        wordCounts[MAX_WORDS - 1].count = 1;
    }
}

void printWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (wordCounts[i].word[0]!= '\0') {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    char text[1000000];
    WordCount wordCounts[MAX_WORDS];
    initializeWordCounts(wordCounts);

    printf("Enter text: ");
    fgets(text, sizeof(text), stdin);

    char* word = strtok(text, " \t\r\n\f\v");
    while (word!= NULL) {
        addWord(wordCounts, word);
        word = strtok(NULL, " \t\r\n\f\v");
    }

    printWordCounts(wordCounts);

    return 0;
}