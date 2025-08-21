//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_SIZE 1000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

void readLog(char *logFilePath, WordCount *wordCounts) {
    FILE *logFile;
    char line[MAX_LOG_SIZE];
    int lineNum = 0;
    logFile = fopen(logFilePath, "r");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
    while (fgets(line, MAX_LOG_SIZE, logFile)!= NULL) {
        lineNum++;
        char *token = strtok(line, " ");
        while (token!= NULL) {
            int i;
            for (i = 0; i < strlen(token); i++) {
                if (!isalpha(token[i])) {
                    token[i] = '\0';
                }
            }
            WordCount *word = NULL;
            int found = 0;
            for (i = 0; i < MAX_WORD_SIZE; i++) {
                if (wordCounts[i].word[0] == '\0') {
                    strcpy(wordCounts[i].word, token);
                    wordCounts[i].count = 1;
                    found = 1;
                    break;
                } else if (strcmp(wordCounts[i].word, token) == 0) {
                    wordCounts[i].count++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                printf("Error: Too many unique words in log file.\n");
                exit(1);
            }
            token = strtok(NULL, " ");
        }
    }
    fclose(logFile);
}

void printWordCounts(WordCount *wordCounts) {
    int i;
    for (i = 0; i < MAX_WORD_SIZE; i++) {
        if (wordCounts[i].word[0]!= '\0') {
            printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
        }
    }
}

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s logFilePath\n", argv[0]);
        exit(1);
    }
    WordCount wordCounts[MAX_WORD_SIZE];
    memset(wordCounts, 0, sizeof(wordCounts));
    readLog(argv[1], wordCounts);
    printWordCounts(wordCounts);
    return 0;
}