//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Dennis Ritchie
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
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *delim = " \t\n\r\f\v";
    WordCount words[MAX_WORD_COUNT];
    int numWords = 0;
    int i;

    // Open the log file for reading
    fp = fopen("logfile.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    // Read the log file line by line
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        // Count the number of words in the line
        char *word = strtok(line, delim);
        while (word!= NULL) {
            numWords++;
            if (numWords >= MAX_WORD_COUNT) {
                printf("Error: too many unique words in log file.\n");
                fclose(fp);
                return 1;
            }
            // Convert the word to lowercase and add it to the word count array
            for (i = 0; i < strlen(word); i++) {
                words[numWords - 1].word[i] = tolower(word[i]);
            }
            words[numWords - 1].count = 1;
            word = strtok(NULL, delim);
        }
    }

    // Print the word count results
    printf("Word count results:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    // Close the log file
    fclose(fp);

    return 0;
}