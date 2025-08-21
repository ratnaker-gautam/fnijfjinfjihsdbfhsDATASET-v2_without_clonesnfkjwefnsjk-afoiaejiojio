//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void countWords(char* text, WordCount* wordCounts, int numWords) {
    char* word = strtok(text, " ");
    while (word!= NULL && numWords > 0) {
        int i;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                wordCounts[i].count++;
                break;
            }
        }
        if (i == numWords) {
            strcpy(wordCounts[numWords - 1].word, word);
            wordCounts[numWords - 1].count = 1;
            numWords++;
        }
        word = strtok(NULL, " ");
    }
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char text[1000];
    printf("Enter a string: ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    int numWords = 0;
    WordCount wordCounts[10];
    char* word = strtok(text, " ");
    while (word!= NULL) {
        if (numWords >= 10) {
            printf("Maximum number of words exceeded.\n");
            break;
        }
        strcpy(wordCounts[numWords].word, word);
        wordCounts[numWords].count = 1;
        numWords++;
        word = strtok(NULL, " ");
    }

    countWords(text, wordCounts, numWords);
    printWordCounts(wordCounts, numWords);

    return 0;
}