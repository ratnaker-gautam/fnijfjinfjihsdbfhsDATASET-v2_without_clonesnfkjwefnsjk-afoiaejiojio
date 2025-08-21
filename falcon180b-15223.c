//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_WORDS 1000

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
    int wordLength = strlen(word);
    if (wordLength > MAX_WORD_LENGTH) {
        printf("Error: Word is too long.\n");
        return;
    }
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wordCounts[i].word, "") == 0) {
            strcpy(wordCounts[i].word, word);
            wordCounts[i].count = 1;
            return;
        } else if (strcmp(wordCounts[i].word, word) == 0) {
            wordCounts[i].count++;
            return;
        }
    }
    printf("Error: Maximum number of words reached.\n");
}

void printWordCounts(WordCount* wordCounts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(wordCounts[i].word, "")!= 0) {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main() {
    char input[1000];
    WordCount wordCounts[MAX_WORDS];
    initializeWordCounts(wordCounts);

    printf("Enter text:\n");
    fgets(input, sizeof(input), stdin);

    char* token = strtok(input, " \t\r\n\f\v,.?!;:");
    while (token!= NULL) {
        addWord(wordCounts, token);
        token = strtok(NULL, " \t\r\n\f\v,.?!;:");
    }

    printWordCounts(wordCounts);

    return 0;
}