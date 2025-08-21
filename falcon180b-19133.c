//Falcon-180B DATASET v1.0 Category: Educational ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char inputBuffer[1024];
    char *word;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read input file and count words
    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        word = strtok(inputBuffer, ",.?!;:\"'");
        while (word!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many unique words.\n");
                return 1;
            }
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordCounts[i].word, word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            word = strtok(NULL, ",.?!;:\"'");
        }
    }

    // Print word counts
    printf("Word counts:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    // Close input file
    fclose(inputFile);

    return 0;
}