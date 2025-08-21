//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: surrealist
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
    char input[MAX_WORD_LENGTH];
    char line[100];
    int i, j, numWords = 0;
    WordCount words[MAX_WORDS];

    // Read in the input file
    FILE* inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    // Loop through each line in the input file
    while (fgets(line, 100, inputFile)!= NULL) {
        numWords = 0;

        // Convert all characters to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Split the line into words
        char* word = strtok(line, " \n\t\r\f\v");
        while (word!= NULL) {
            // Check if the word is already in the array
            for (j = 0; j < numWords; j++) {
                if (strcmp(words[j].word, word) == 0) {
                    // If it is, increment the count
                    words[j].count++;
                    break;
                }
            }
            // If the word is not in the array, add it
            if (j == numWords) {
                strcpy(words[numWords].word, word);
                words[numWords].count = 1;
                numWords++;
            }
            // Move on to the next word
            word = strtok(NULL, " \n\t\r\f\v");
        }
    }

    // Print out the word count
    printf("Word count:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Clean up
    fclose(inputFile);
    return 0;
}