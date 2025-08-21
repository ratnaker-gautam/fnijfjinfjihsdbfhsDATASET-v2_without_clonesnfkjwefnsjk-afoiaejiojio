//Falcon-180B DATASET v1.0 Category: Text processing ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *inputFile;
    char line[MAX_WORD_LENGTH];
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Open input file
    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    // Read input file line by line
    while (fgets(line, MAX_WORD_LENGTH, inputFile)!= NULL) {
        // Convert line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize line into words
        char *token = strtok(line, " \t\n\r\f");
        while (token!= NULL) {
            // Check if word is already in hash table
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // If word is not in hash table, add it
            if (!found) {
                if (numWords >= MAX_WORDS) {
                    printf("Hash table is full.\n");
                    return 1;
                }
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " \t\n\r\f");
        }
    }

    // Print word counts
    printf("Word Counts:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close input file
    fclose(inputFile);

    return 0;
}