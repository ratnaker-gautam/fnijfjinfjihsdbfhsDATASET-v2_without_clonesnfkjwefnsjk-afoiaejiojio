//Falcon-180B DATASET v1.0 Category: Database querying ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define MAX_WORD_LEN 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    const WordCount *wc1 = a;
    const WordCount *wc2 = b;

    return strcmp(wc1->word, wc2->word);
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LEN];
    char word[MAX_WORD_LEN];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(line, MAX_WORD_LEN, inputFile)!= NULL) {
        int wordIndex = 0;
        char *token = strtok(line, ",.-?!;:");

        while (token!= NULL) {
            strcpy(wordCounts[numWords].word, token);
            wordCounts[numWords].count = 1;
            numWords++;

            if (numWords >= MAX_WORDS) {
                printf("Maximum number of words reached.\n");
                break;
            }

            token = strtok(NULL, ",.-?!;:");
        }
    }

    fclose(inputFile);

    printWordCounts(wordCounts, numWords);

    return 0;
}