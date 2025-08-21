//Falcon-180B DATASET v1.0 Category: Educational ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 20

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wcA = (const WordCount*)a;
    const WordCount* wcB = (const WordCount*)b;

    return strcmp(wcA->word, wcB->word);
}

int main() {
    char inputString[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    srand(time(NULL));

    printf("Enter a string: ");
    fgets(inputString, MAX_WORD_LENGTH, stdin);

    // Remove newline character from input string
    inputString[strcspn(inputString, "\n")] = '\0';

    // Split input string into words
    char* token = strtok(inputString, " ");
    while (token!= NULL) {
        strcpy(word, token);
        for (i = 0; i < strlen(word); i++) {
            word[i] = tolower(word[i]);
        }
        int found = 0;
        for (i = 0; i < numWords; i++) {
            if (strcmp(word, wordCounts[i].word) == 0) {
                found = 1;
                wordCounts[i].count++;
                break;
            }
        }
        if (!found) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many unique words.\n");
                exit(1);
            }
            strcpy(wordCounts[numWords].word, word);
            wordCounts[numWords].count = 1;
            numWords++;
        }
        token = strtok(NULL, " ");
    }

    // Sort words alphabetically
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    // Print word counts
    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}