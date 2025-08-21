//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_SIZE 1000000 // Maximum size of the log file
#define MAX_WORD_LENGTH 50 // Maximum length of a word
#define MAX_NUM_WORDS 1000 // Maximum number of unique words to store

typedef struct {
    char word[MAX_WORD_LENGTH]; // Word to store
    int count; // Number of times the word appears
} WordCount;

int main() {
    FILE *logFile;
    char logLine[MAX_LOG_SIZE];
    int numWords = 0; // Number of unique words found
    WordCount words[MAX_NUM_WORDS]; // Array to store unique words and their counts

    // Open the log file
    logFile = fopen("logfile.txt", "r");
    if (logFile == NULL) {
        printf("Error opening log file\n");
        exit(1);
    }

    // Read the log file line by line
    while (fgets(logLine, MAX_LOG_SIZE, logFile)!= NULL) {
        // Convert all characters to lowercase
        for (int i = 0; i < strlen(logLine); i++) {
            logLine[i] = tolower(logLine[i]);
        }

        // Tokenize the log line into words
        char *token = strtok(logLine, " ");
        while (token!= NULL) {
            // Check if the word is already in the array
            int found = 0;
            for (int i = 0; i < numWords; i++) {
                if (strcmp(token, words[i].word) == 0) {
                    words[i].count++;
                    found = 1;
                    break;
                }
            }

            // If the word is not in the array, add it
            if (!found) {
                if (numWords == MAX_NUM_WORDS) {
                    printf("Maximum number of unique words exceeded\n");
                    exit(1);
                }
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }

            token = strtok(NULL, " ");
        }
    }

    // Close the log file
    fclose(logFile);

    // Print the word counts
    printf("Word counts:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}