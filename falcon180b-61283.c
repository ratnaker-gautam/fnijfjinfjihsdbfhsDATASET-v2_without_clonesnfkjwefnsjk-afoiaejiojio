//Falcon-180B DATASET v1.0 Category: Fitness Tracker ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordA = (const WordCount*)a;
    const WordCount* wordB = (const WordCount*)b;

    return strcmp(wordA->word, wordB->word);
}

void printWordCounts(WordCount* wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; ++i) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    char line[1000];
    WordCount wordCounts[1000];
    int numWords = 0;

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            int len = strlen(word);
            if (len > MAX_WORD_LEN) {
                len = MAX_WORD_LEN;
            }
            strncpy(wordCounts[numWords].word, word, len);
            wordCounts[numWords].count = 1;
            ++numWords;

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    printWordCounts(wordCounts, numWords);

    return 0;
}