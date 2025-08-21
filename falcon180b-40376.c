//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 100000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main() {
    FILE *logFile;
    char logBuffer[MAX_LOG_SIZE];
    WordCount wordCounts[100];
    int numWords = 0;
    int i = 0;

    // Open the log file for reading
    logFile = fopen("logfile.txt", "r");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    // Read the log file into a buffer
    fseek(logFile, 0, SEEK_END);
    int logSize = ftell(logFile);
    rewind(logFile);
    fread(logBuffer, 1, logSize, logFile);
    fclose(logFile);

    // Tokenize the log buffer into words
    char *token = strtok(logBuffer, ",.?!;:");
    while (token!= NULL) {
        // Check if the word is already in the array
        for (i = 0; i < numWords; i++) {
            if (strcmp(token, wordCounts[i].word) == 0) {
                // Increment the count for the existing word
                wordCounts[i].count++;
                break;
            }
        }
        // If the word is not in the array, add it
        if (i == numWords) {
            strncpy(wordCounts[numWords].word, token, MAX_WORD_SIZE - 1);
            wordCounts[numWords].word[MAX_WORD_SIZE - 1] = '\0';
            wordCounts[numWords].count = 1;
            numWords++;
        }
        // Get the next token
        token = strtok(NULL, ",.?!;:");
    }

    // Print the word counts
    printf("Word Counts:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}