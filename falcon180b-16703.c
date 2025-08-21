//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_LINES 1000
#define MAX_WORD_LENGTH 50

// Structure to hold word and frequency
typedef struct {
    char word[MAX_WORD_LENGTH];
    int frequency;
} WordFrequency;

// Function to compare two WordFrequency structures based on frequency
int compareFrequency(const void *a, const void *b) {
    WordFrequency *wordA = (WordFrequency *)a;
    WordFrequency *wordB = (WordFrequency *)b;
    return wordB->frequency - wordA->frequency;
}

int main() {
    FILE *logFile;
    char logLine[MAX_LOG_LINES];
    int numLogLines = 0;
    WordFrequency words[MAX_LOG_LINES];
    int numWords = 0;

    // Open the log file for reading
    logFile = fopen("logfile.txt", "r");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    // Read each line of the log file
    while (fgets(logLine, MAX_LOG_LINES, logFile)!= NULL) {
        numLogLines++;

        // Convert all words to lowercase
        for (int i = 0; i < strlen(logLine); i++) {
            if (isalpha(logLine[i])) {
                logLine[i] = tolower(logLine[i]);
            }
        }

        // Tokenize the line into words
        char *token = strtok(logLine, " ");
        while (token!= NULL) {
            if (numWords >= MAX_LOG_LINES) {
                printf("Error: Too many words in log file.\n");
                exit(1);
            }
            strcpy(words[numWords].word, token);
            numWords++;
            token = strtok(NULL, " ");
        }
    }

    // Close the log file
    fclose(logFile);

    // Sort the words by frequency
    qsort(words, numWords, sizeof(WordFrequency), compareFrequency);

    // Print the word frequencies
    printf("Word frequencies:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}