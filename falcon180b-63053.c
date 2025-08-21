//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_LINES 100000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *logFile;
    char logLine[MAX_LOG_LINES];
    char *token;
    WordCount words[MAX_WORD_LENGTH];
    int numWords = 0;

    if (argc!= 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    logFile = fopen(argv[1], "r");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    while (fgets(logLine, MAX_LOG_LINES, logFile)!= NULL) {
        token = strtok(logLine, " ");
        while (token!= NULL) {
            if (numWords >= MAX_WORD_LENGTH) {
                printf("Too many words in log file.\n");
                fclose(logFile);
                return 1;
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
            token = strtok(NULL, " ");
        }
    }

    fclose(logFile);

    printf("Word count:\n");
    for (int i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}