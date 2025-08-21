//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initializeWordCounts(WordCount *wordCounts, int numWords) {
    for (int i = 0; i < numWords; i++) {
        wordCounts[i].count = 0;
        strcpy(wordCounts[i].word, "");
    }
}

void readWords(FILE *file, char *line, WordCount *wordCounts, int numWords) {
    char *token = strtok(line, ",.?!;:");
    while (token!= NULL) {
        int wordIndex = 0;
        while (wordCounts[wordIndex].count >= MAX_WORD_LENGTH) {
            wordIndex++;
        }
        strncpy(wordCounts[wordIndex].word, token, MAX_WORD_LENGTH - 1);
        wordCounts[wordIndex].word[MAX_WORD_LENGTH - 1] = '\0';
        wordCounts[wordIndex].count++;
        token = strtok(NULL, ",.?!;:");
        wordIndex++;
    }
}

void printWordCounts(WordCount *wordCounts, int numWords) {
    printf("Word\tCount\n");
    for (int i = 0; i < numWords; i++) {
        if (wordCounts[i].count > 0) {
            printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        printf("Error opening output file.\n");
        fclose(inputFile);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    WordCount wordCounts[100];
    initializeWordCounts(wordCounts, 100);

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        readWords(inputFile, line, wordCounts, 100);
    }

    printWordCounts(wordCounts, 100);

    fclose(inputFile);
    fclose(outputFile);

    return 0;
}