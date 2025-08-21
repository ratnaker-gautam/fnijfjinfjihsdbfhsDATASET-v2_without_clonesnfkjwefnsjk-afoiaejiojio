//Falcon-180B DATASET v1.0 Category: Text processing ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordFrequency;

int main() {
    FILE *inputFile;
    char line[1024];
    char *token;
    WordFrequency words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open the input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read in the lines of the file
    while (fgets(line, sizeof(line), inputFile)!= NULL) {
        numWords = 0;
        // Tokenize the line into words
        token = strtok(line, ",.?!;:()\"'");
        while (token!= NULL) {
            // Convert the word to lowercase and remove any non-alphabetic characters
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                }
            }
            // Check if the word is already in the array
            bool found = false;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = true;
                    break;
                }
            }
            // If the word is not found, add it to the array
            if (!found) {
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            // Get the next word
            token = strtok(NULL, ",.?!;:()\"'");
        }
    }

    // Sort the words by frequency
    for (i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (words[j].count > words[i].count) {
                WordFrequency temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print out the word frequencies
    printf("Word frequencies:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the input file
    fclose(inputFile);

    return 0;
}