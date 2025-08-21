//Falcon-180B DATASET v1.0 Category: Text processing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char inputLine[MAX_WORD_LENGTH];
    char *token;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Initialize all word counts to zero
    for (int i = 0; i < MAX_WORDS; i++) {
        wordCounts[i].count = 0;
    }

    while (fgets(inputLine, MAX_WORD_LENGTH, inputFile)!= NULL) {
        // Convert input line to lowercase
        for (int i = 0; i < strlen(inputLine); i++) {
            inputLine[i] = tolower(inputLine[i]);
        }

        // Tokenize input line into words
        token = strtok(inputLine, " ");
        while (token!= NULL) {
            // Check if word already exists in word counts
            for (int i = 0; i < numWords; i++) {
                if (strcmp(wordCounts[i].word, token) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            // If word does not exist, add it to word counts
            if (numWords < MAX_WORDS) {
                strcpy(wordCounts[numWords].word, token);
                wordCounts[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " ");
        }
    }

    // Print word counts
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    fclose(inputFile);
    return 0;
}