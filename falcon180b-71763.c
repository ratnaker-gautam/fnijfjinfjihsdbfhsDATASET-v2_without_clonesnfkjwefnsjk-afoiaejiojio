//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000 // Maximum number of words to store
#define MAX_WORD_LENGTH 100 // Maximum length of a word

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *fp;
    char line[1024];
    char *token;
    WordCount words[MAX_WORDS];
    int numWords = 0;
    int i;

    // Initialize all word counts to zero
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].count = 0;
    }

    // Open the log file for reading
    fp = fopen("logfile.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    // Read each line of the log file
    while (fgets(line, sizeof(line), fp)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        token = strtok(line, " ");
        while (token!= NULL) {
            // Check if we have reached the maximum number of words
            if (numWords >= MAX_WORDS) {
                printf("Warning: Maximum number of words reached.\n");
                break;
            }

            // Check if the word is already in the array
            int found = 0;
            for (i = 0; i < numWords; i++) {
                if (strcmp(words[i].word, token) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // Add the word to the array if it is not already there
            if (!found) {
                strncpy(words[numWords].word, token, MAX_WORD_LENGTH);
                words[numWords].word[MAX_WORD_LENGTH - 1] = '\0'; // Ensure null termination
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " ");
        }
    }

    // Close the log file
    fclose(fp);

    // Print the word counts
    printf("Word counts:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}