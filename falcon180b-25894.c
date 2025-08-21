//Falcon-180B DATASET v1.0 Category: Word Frequency Counter ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 10000
#define MAX_WORD_LENGTH 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *inputFile;
    char line[1024];
    int numWords = 0;
    WordFrequency words[MAX_WORDS];
    char *delimiters = " \t\n\r\f\v.,;:!?()[]{}<>\"'";
    char *token;
    int wordIndex = 0;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    // Read input file
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        numWords = 0;

        // Tokenize line
        token = strtok(line, delimiters);
        while (token!= NULL) {
            if (numWords >= MAX_WORDS) {
                printf("Error: Too many unique words.\n");
                return 1;
            }

            // Convert to lowercase
            for (int i = 0; i < strlen(token); i++) {
                token[i] = tolower(token[i]);
            }

            // Check for existing word
            int found = 0;
            for (int i = 0; i < wordIndex; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add new word
            if (!found) {
                strcpy(words[wordIndex].word, token);
                words[wordIndex].count = 1;
                wordIndex++;
            }

            numWords++;
            token = strtok(NULL, delimiters);
        }
    }

    // Close input file
    fclose(inputFile);

    // Sort words by frequency
    for (int i = 0; i < wordIndex - 1; i++) {
        for (int j = i + 1; j < wordIndex; j++) {
            if (words[i].count < words[j].count) {
                WordFrequency temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print word frequencies
    printf("Word Frequencies:\n");
    for (int i = 0; i < wordIndex; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}