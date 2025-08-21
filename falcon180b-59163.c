//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_LINES 100000
#define MAX_WORD_LENGTH 100
#define MAX_WORD_COUNT 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main(int argc, char *argv[]) {
    FILE *logFile;
    char logLine[MAX_LOG_LINES];
    char *word;
    int wordCount = 0;
    WordCount wordCounts[MAX_WORD_COUNT];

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
        word = strtok(logLine, " \t\r\n\f\v");
        while (word!= NULL) {
            int i;
            for (i = 0; i < wordCount; i++) {
                if (strcmp(wordCounts[i].word, word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }
            if (i == wordCount) {
                if (wordCount >= MAX_WORD_COUNT) {
                    printf("Maximum word count reached.\n");
                    break;
                }
                strncpy(wordCounts[wordCount].word, word, MAX_WORD_LENGTH);
                wordCounts[wordCount].count = 1;
                wordCount++;
            }
            word = strtok(NULL, " \t\r\n\f\v");
        }
    }

    fclose(logFile);

    printf("Word\tCount\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s\t%d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}