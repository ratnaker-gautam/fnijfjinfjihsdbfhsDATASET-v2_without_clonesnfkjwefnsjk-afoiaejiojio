//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_LINE_LEN 100
#define MAX_WORD_LEN 20
#define MAX_WORD_COUNT 100

typedef struct {
    char word[MAX_WORD_LEN];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordCountA = (const WordCount*)a;
    const WordCount* wordCountB = (const WordCount*)b;

    return strcmp(wordCountA->word, wordCountB->word);
}

int main() {
    FILE* inputFile;
    char line[MAX_LINE_LEN];
    char word[MAX_WORD_LEN];
    int wordCount = 0;
    WordCount wordCounts[MAX_WORD_COUNT];

    inputFile = fopen("post-apocalyptic.txt", "r");
    if (inputFile == NULL) {
        fprintf(stderr, "Error: could not open input file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LEN, inputFile)!= NULL) {
        char* wordStart = line;
        while ((wordStart = strtok(wordStart, ",.?!;:\"'"))!= NULL) {
            strncpy(word, wordStart, MAX_WORD_LEN);
            word[strcspn(word, ",.?!;:\"'")] = '\0';
            if (word[0]!= '\0') {
                wordCount++;
                if (wordCount >= MAX_WORD_COUNT) {
                    fprintf(stderr, "Error: too many unique words.\n");
                    exit(1);
                }
                strcpy(wordCounts[wordCount - 1].word, word);
                wordCounts[wordCount - 1].count = 1;
            }
        }
    }

    fclose(inputFile);

    qsort(wordCounts, wordCount, sizeof(WordCount), compareWords);

    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}