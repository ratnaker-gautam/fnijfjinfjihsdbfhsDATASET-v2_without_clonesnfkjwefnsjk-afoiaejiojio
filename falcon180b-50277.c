//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int main() {
    FILE *logFile;
    char logLine[MAX_LOG_SIZE];
    WordCount wordCounts[MAX_WORD_SIZE];
    int numWords = 0;

    // Open the log file for reading
    logFile = fopen("logfile.txt", "r");
    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    // Read the log file line by line
    while (fgets(logLine, MAX_LOG_SIZE, logFile)!= NULL) {
        // Split the line into words
        char *word = strtok(logLine, " ");
        while (word!= NULL) {
            // Check if the word is already in the word count array
            int i;
            for (i = 0; i < numWords; i++) {
                if (strcmp(word, wordCounts[i].word) == 0) {
                    // Word already exists, increment count
                    wordCounts[i].count++;
                    break;
                }
            }
            // Word does not exist, add it to the array
            if (i == numWords) {
                strcpy(wordCounts[numWords].word, word);
                wordCounts[numWords].count = 1;
                numWords++;
                if (numWords >= MAX_WORD_SIZE) {
                    printf("Error: too many unique words in log file.\n");
                    exit(1);
                }
            }
            word = strtok(NULL, " ");
        }
    }

    // Print the word counts
    printf("Word Counts:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    // Close the log file
    fclose(logFile);
    return 0;
}