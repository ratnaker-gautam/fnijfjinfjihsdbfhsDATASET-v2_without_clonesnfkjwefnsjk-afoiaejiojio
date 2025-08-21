//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *logfile;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount words[MAX_WORD_COUNT];
    int numWords = 0;
    int i;

    // Open the log file for reading
    logfile = fopen("logfile.txt", "r");
    if (logfile == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    // Read in each line of the log file
    while (fgets(line, MAX_LINE_LENGTH, logfile)!= NULL) {
        // Convert the line to lowercase
        for (i = 0; i < strlen(line); i++) {
            line[i] = tolower(line[i]);
        }

        // Tokenize the line into words
        char *token = strtok(line, " ");
        while (token!= NULL) {
            // Skip common words like "the", "and", etc.
            if (strcmp(token, "the")!= 0 && strcmp(token, "and")!= 0 && strcmp(token, "a")!= 0 && strcmp(token, "an")!= 0 && strcmp(token, "to")!= 0 && strcmp(token, "in")!= 0 && strcmp(token, "of")!= 0 && strcmp(token, "on")!= 0 && strcmp(token, "at")!= 0 && strcmp(token, "with")!= 0) {
                // Copy the word to the words array
                strcpy(words[numWords].word, token);
                words[numWords].count = 1;
                numWords++;
            }
            token = strtok(NULL, " ");
        }
    }

    // Sort the words array by frequency
    for (i = 0; i < numWords - 1; i++) {
        for (int j = i + 1; j < numWords; j++) {
            if (words[j].count > words[i].count) {
                WordCount temp = words[i];
                words[i] = words[j];
                words[j] = temp;
            }
        }
    }

    // Print the results
    printf("Word\t\tFrequency\n");
    for (i = 0; i < numWords; i++) {
        printf("%s\t%d\n", words[i].word, words[i].count);
    }

    // Close the log file
    fclose(logfile);

    return 0;
}