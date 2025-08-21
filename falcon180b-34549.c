//Falcon-180B DATASET v1.0 Category: Text processing ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

int main() {
    FILE *inputFile = NULL;
    char inputLine[1000];
    char *word = NULL;
    size_t wordLen = 0;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    while (fgets(inputLine, sizeof(inputLine), inputFile)!= NULL) {
        word = strtok(inputLine, ",.!?;:\"'");
        while (word!= NULL) {
            wordLen = strlen(word);
            if (wordLen > MAX_WORD_LENGTH) {
                wordLen = MAX_WORD_LENGTH;
            }
            strncpy(wordCounts[numWords].word, word, wordLen);
            wordCounts[numWords].word[wordLen] = '\0';
            wordCounts[numWords].count = 1;
            numWords++;

            word = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}