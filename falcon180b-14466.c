//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE* inputFile = NULL;
    char inputLine[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int totalWords = 0;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read input file
    while (fgets(inputLine, MAX_WORD_LENGTH, inputFile)!= NULL) {
        totalWords += countWords(inputLine, wordCounts, &numWords);
    }

    // Close input file
    fclose(inputFile);

    // Print word counts
    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}

int countWords(char* inputLine, WordCount* wordCounts, int* numWords) {
    int wordCount = 0;
    char* word = strtok(inputLine, " ");
    while (word!= NULL) {
        if (strlen(word) > 0) {
            wordCount++;
        }
        if (*numWords >= MAX_WORDS) {
            printf("Error: Maximum number of words exceeded.\n");
            return -1;
        }
        strcpy(wordCounts[*numWords].word, word);
        wordCounts[*numWords].count = 1;
        (*numWords)++;
        word = strtok(NULL, " ");
    }
    return wordCount;
}