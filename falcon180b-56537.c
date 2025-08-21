//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100000
#define MAX_WORD_LENGTH 100

struct WordFrequency {
    char word[MAX_WORD_LENGTH];
    int frequency;
};

int compareWords(const void *a, const void *b) {
    return strcmp(*(char **)a, *(char **)b);
}

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    char *token;
    struct WordFrequency *wordFrequencyArray;
    int wordCount = 0;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Allocate memory for word frequency array
    wordFrequencyArray = (struct WordFrequency *)malloc(MAX_WORDS * sizeof(struct WordFrequency));
    if (wordFrequencyArray == NULL) {
        printf("Error allocating memory for word frequency array.\n");
        fclose(inputFile);
        return 1;
    }

    // Read input file and count word frequencies
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            if (wordCount >= MAX_WORDS) {
                printf("Error: Maximum number of words exceeded.\n");
                fclose(inputFile);
                free(wordFrequencyArray);
                return 1;
            }
            strcpy(wordFrequencyArray[wordCount].word, token);
            wordFrequencyArray[wordCount].frequency = 1;
            wordCount++;
            token = strtok(NULL, ",.?!;:");
        }
    }

    // Sort word frequency array by word frequency in descending order
    qsort(wordFrequencyArray, wordCount, sizeof(struct WordFrequency), compareWords);

    // Print word frequency count
    printf("Word\tFrequency\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", wordFrequencyArray[i].word, wordFrequencyArray[i].frequency);
    }

    // Free memory and close input file
    free(wordFrequencyArray);
    fclose(inputFile);

    return 0;
}