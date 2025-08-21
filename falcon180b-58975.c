//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000 // Maximum number of unique words to store
#define MAX_WORD_LENGTH 50 // Maximum length of a word

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *inputFile;
    char inputBuffer[1024];
    char *token;
    WordFrequency wordFrequencies[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");

    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(inputBuffer, sizeof(inputBuffer), inputFile)!= NULL) {
        token = strtok(inputBuffer, ",.?!;:\"'()[]{}<>");

        while (token!= NULL) {
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(wordFrequencies[i].word, token) == 0) {
                    wordFrequencies[i].count++;
                    break;
                }
            }

            if (i == numWords) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Too many unique words.\n");
                    return 1;
                }

                strcpy(wordFrequencies[numWords].word, token);
                wordFrequencies[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, ",.?!;:\"'()[]{}<>");
        }
    }

    fclose(inputFile);

    printf("Word frequencies:\n");

    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordFrequencies[i].word, wordFrequencies[i].count);
    }

    return 0;
}