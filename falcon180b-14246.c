//Falcon-180B DATASET v1.0 Category: Text processing ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*) a;
    const WordCount* wordB = (const WordCount*) b;
    return strcmp(wordA->word, wordB->word);
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);
    for (int i = 0; i < numWords; ++i) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    char input[MAX_WORD_LENGTH];
    char word[MAX_WORD_LENGTH];
    int numWords = 0;
    WordCount* wordCounts = malloc(MAX_WORDS * sizeof(WordCount));
    if (wordCounts == NULL) {
        printf("Error: Could not allocate memory for word counts.\n");
        return 1;
    }
    printf("Enter text to process:\n");
    while (fgets(input, MAX_WORD_LENGTH, stdin)!= NULL) {
        char* token = strtok(input, ",.?!;:");
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                return 1;
            }
            strcpy(wordCounts[numWords].word, token);
            ++wordCounts[numWords].count;
            ++numWords;
            token = strtok(NULL, ",.?!;:");
        }
    }
    printWordCounts(wordCounts, numWords);
    free(wordCounts);
    return 0;
}