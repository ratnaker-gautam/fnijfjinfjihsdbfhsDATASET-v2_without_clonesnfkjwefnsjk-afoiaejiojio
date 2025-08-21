//Falcon-180B DATASET v1.0 Category: Natural Language Date Converter ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LEN 32
#define MAX_SENTENCE_LEN 256

typedef struct {
    char *word;
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *inputFile;
    char inputBuffer[MAX_SENTENCE_LEN];
    char *token;
    WordCount wordCounts[100];
    int numWords = 0;
    int i;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening file '%s'\n", argv[1]);
        return 1;
    }

    while (fgets(inputBuffer, MAX_SENTENCE_LEN, inputFile)!= NULL) {
        token = strtok(inputBuffer, ",.!?;:\"'");
        while (token!= NULL) {
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == numWords) {
                if (numWords >= 100) {
                    printf("Error: Too many unique words (max 100)\n");
                    fclose(inputFile);
                    return 1;
                }
                wordCounts[numWords].word = strdup(token);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, ",.!?;:\"'");
        }
    }

    fclose(inputFile);

    printf("Word\tCount\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}