//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int main() {
    FILE *logFile;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int lineNumber = 0;
    int wordCount = 0;
    WordCount wordList[MAX_WORD_COUNT];

    logFile = fopen("logfile.txt", "r");

    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, logFile)!= NULL) {
        lineNumber++;
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (strlen(token) > MAX_WORD_LENGTH) {
                printf("Error: word longer than %d characters at line %d.\n", MAX_WORD_LENGTH, lineNumber);
                exit(1);
            }
            strcpy(word, token);
            int i;
            for (i = 0; i < strlen(word); i++) {
                if (!isalpha(word[i])) {
                    word[i] = '\0';
                }
            }
            int j;
            for (j = 0; j < wordCount; j++) {
                if (strcmp(wordList[j].word, word) == 0) {
                    wordList[j].count++;
                    break;
                }
            }
            if (j == wordCount) {
                if (wordCount >= MAX_WORD_COUNT) {
                    printf("Error: too many unique words.\n");
                    exit(1);
                }
                strcpy(wordList[wordCount].word, word);
                wordList[wordCount].count = 1;
                wordCount++;
            }
            token = strtok(NULL, " ");
        }
    }

    fclose(logFile);

    printf("Total lines: %d\n", lineNumber);
    printf("Total words: %d\n", wordCount);

    int maxWordLength = 0;
    for (int i = 0; i < wordCount; i++) {
        if (strlen(wordList[i].word) > maxWordLength) {
            maxWordLength = strlen(wordList[i].word);
        }
    }

    printf("Longest word length: %d\n", maxWordLength);

    int maxWordCount = 0;
    for (int i = 0; i < wordCount; i++) {
        if (wordList[i].count > maxWordCount) {
            maxWordCount = wordList[i].count;
        }
    }

    printf("Most frequent word count: %d\n", maxWordCount);

    return 0;
}