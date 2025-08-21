//Falcon-180B DATASET v1.0 Category: File handling ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100

typedef struct {
    char word[MAX_WORDS];
    int count;
} WordFrequency;

int main() {
    FILE *inputFile;
    FILE *outputFile;
    char line[256];
    char word[MAX_WORDS];
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read in words and count their frequency
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        char *token;
        char *delimiter = ",.?!;:";
        token = strtok(line, delimiter);
        while (token!= NULL) {
            strcpy(word, token);
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, word) == 0) {
                    words[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: too many unique words.\n");
                    exit(1);
                }
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, delimiter);
        }
    }

    // Sort words by frequency
    for (i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (words[j].count > words[i].count) {
                WordFrequency temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Write results to output file
    outputFile = fopen("output.txt", "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        exit(1);
    }
    for (i = 0; i < numWords; i++) {
        fprintf(outputFile, "%s: %d\n", words[i].word, words[i].count);
    }
    fclose(outputFile);

    // Print summary
    printf("Total words: %d\n", numWords);
    printf("Unique words: %d\n", numWords);

    return 0;
}