//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordCountA = (const WordCount*)a;
    const WordCount* wordCountB = (const WordCount*)b;

    return strcmp(wordCountA->word, wordCountB->word);
}

void countWords(const char* input, WordCount* wordCounts, int maxWords) {
    char* token = strtok(input, ",.?!;:");
    while (token!= NULL && maxWords > 0) {
        if (strlen(token) <= MAX_WORD_LENGTH) {
            int i;
            for (i = 0; i < maxWords; ++i) {
                if (strcmp(wordCounts[i].word, token) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == maxWords) {
                strcpy(wordCounts[maxWords - 1].word, token);
                wordCounts[maxWords - 1].count = 1;
                --maxWords;
            }
        }
        token = strtok(NULL, ",.?!;:");
    }
}

void printWordCounts(const WordCount* wordCounts, int numWords) {
    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    for (int i = 0; i < numWords; ++i) {
        printf("%-20s %d\n", wordCounts[i].word, wordCounts[i].count);
    }
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <input file>\n", argv[0]);
        return 1;
    }

    FILE* inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    WordCount wordCounts[1000];
    int numWords = 0;

    char inputBuffer[4096];
    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        countWords(inputBuffer, wordCounts, numWords);
    }

    fclose(inputFile);

    printWordCounts(wordCounts, numWords);

    return 0;
}