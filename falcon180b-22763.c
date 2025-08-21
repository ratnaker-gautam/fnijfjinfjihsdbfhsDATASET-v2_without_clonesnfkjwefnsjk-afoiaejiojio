//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    const WordCount* wordCountA = (const WordCount*)a;
    const WordCount* wordCountB = (const WordCount*)b;

    return strcmp(wordCountA->word, wordCountB->word);
}

int main() {
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    char line[1000];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char* word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many unique words in input file.\n");
                fclose(inputFile);
                return 2;
            }

            WordCount wordCount;
            strcpy(wordCount.word, word);
            wordCount.count = 0;

            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordCounts[i].word, word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }

            if (i == numWords) {
                wordCounts[numWords++] = wordCount;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    fclose(inputFile);

    qsort(wordCounts, numWords, sizeof(WordCount), compareWords);

    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}