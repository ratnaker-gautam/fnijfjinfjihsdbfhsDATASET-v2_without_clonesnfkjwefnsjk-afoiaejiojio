//Falcon-180B DATASET v1.0 Category: Spam Detection System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 20

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    char input[10000];
    char *token;
    char *delimiters = ",.?!;:\"'()[]{}<>";
    int numWords = 0;
    WordCount *wordCounts = malloc(MAX_WORDS * sizeof(WordCount));
    int i;

    printf("Enter a block of text:\n");
    fgets(input, sizeof(input), stdin);

    token = strtok(input, delimiters);
    while (token!= NULL) {
        if (numWords >= MAX_WORDS) {
            printf("Error: Maximum number of words (%d) exceeded.\n", MAX_WORDS);
            exit(1);
        }

        strcpy(wordCounts[numWords].word, token);
        wordCounts[numWords].count = 1;
        numWords++;

        token = strtok(NULL, delimiters);
    }

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    free(wordCounts);
    return 0;
}