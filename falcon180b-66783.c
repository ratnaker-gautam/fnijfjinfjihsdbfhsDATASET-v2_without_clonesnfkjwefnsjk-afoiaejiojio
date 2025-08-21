//Falcon-180B DATASET v1.0 Category: Text processing ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORDS 1000
#define WORD_LENGTH 100

typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char line[WORD_LENGTH];
    char *word;
    WordCount wordCounts[MAX_WORDS];
    int numWords = 0;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read input file
    while (fgets(line, WORD_LENGTH, inputFile)!= NULL) {
        // Convert line to lowercase
        for (int i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        word = strtok(line, ",.?!;:");
        while (word!= NULL) {
            // Check if word is already in wordCounts array
            int wordFound = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(word, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    wordFound = 1;
                    break;
                }
            }

            // If word is not found, add it to wordCounts array
            if (!wordFound) {
                if (numWords >= MAX_WORDS) {
                    printf("Error: Maximum number of words reached.\n");
                    return 1;
                }
                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
            }

            word = strtok(NULL, ",.?!;:");
        }
    }

    // Close input file
    fclose(inputFile);

    // Print word counts
    printf("Word Counts:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}