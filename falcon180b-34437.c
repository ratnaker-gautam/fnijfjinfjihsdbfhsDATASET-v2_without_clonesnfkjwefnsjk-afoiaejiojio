//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: Dennis Ritchie
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_WORDS 1000000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    char inputString[1000000];
    char *word;
    char *delimiter = " \t\n\r\f\v.,;:!?()[]{}<>\"'`~-+=_/\\|@#$%^&*()_+-=0987654321";
    WordFrequency *wordFrequencies = NULL;
    int numWords = 0;
    int wordLength;

    printf("Enter a string: ");
    fgets(inputString, sizeof(inputString), stdin);
    inputString[strcspn(inputString, "\n")] = '\0';

    word = strtok(inputString, delimiter);
    while (word!= NULL) {
        wordLength = strlen(word);
        if (wordLength > 0 && wordLength <= MAX_WORD_LENGTH) {
            if (numWords >= MAX_WORDS) {
                printf("Too many words. Exiting.\n");
                exit(1);
            }
            wordFrequencies = realloc(wordFrequencies, sizeof(WordFrequency) * ++numWords);
            strcpy(wordFrequencies[numWords - 1].word, word);
            wordFrequencies[numWords - 1].count = 1;
        }
        word = strtok(NULL, delimiter);
    }

    qsort(wordFrequencies, numWords, sizeof(WordFrequency), compareWords);

    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    return 0;
}