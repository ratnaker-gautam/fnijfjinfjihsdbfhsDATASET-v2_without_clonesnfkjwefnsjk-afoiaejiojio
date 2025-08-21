//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: complete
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

int compareWords(const void *a, const void *b) {
    const WordCount *wordA = a;
    const WordCount *wordB = b;

    return strcmp(wordA->word, wordB->word);
}

int main(int argc, char *argv[]) {
    FILE *logFile;
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    int lineCount = 0;
    WordCount wordCounts[MAX_WORD_COUNT];
    int wordCount = 0;

    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    logFile = fopen(argv[1], "r");

    if (logFile == NULL) {
        printf("Error opening log file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, logFile)!= NULL) {
        lineCount++;

        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (wordCount >= MAX_WORD_COUNT) {
                printf("Maximum word count reached!\n");
                break;
            }

            int wordLength = strlen(token);
            if (wordLength >= MAX_WORD_LENGTH) {
                printf("Skipping word '%s' (too long)\n", token);
                continue;
            }

            strcpy(wordCounts[wordCount].word, token);
            wordCounts[wordCount].count = 1;
            wordCount++;

            token = strtok(NULL, " ");
        }
    }

    fclose(logFile);

    qsort(wordCounts, wordCount, sizeof(WordCount), compareWords);

    printf("Log file analysis:\n");
    printf("--------------------\n");
    printf("Total lines: %d\n", lineCount);
    printf("Total words: %d\n", wordCount);
    printf("Unique words: %d\n", wordCount);
    printf("Top 10 most frequent words:\n");

    for (int i = 0; i < 10 && i < wordCount; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}