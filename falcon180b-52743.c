//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 2048
#define MAX_WORD_LENGTH 64
#define MAX_WORD_COUNT 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void* a, const void* b) {
    WordCount* wordA = (WordCount*)a;
    WordCount* wordB = (WordCount*)b;

    int result = strcmp(wordA->word, wordB->word);
    if (result == 0) {
        result = wordA->count - wordB->count;
    }

    return result;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE* logFile = fopen(argv[1], "r");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount wordCounts[MAX_WORD_COUNT];
    int wordCount = 0;

    while (fgets(line, MAX_LINE_LENGTH, logFile)!= NULL) {
        char* token = strtok(line, " ");
        while (token!= NULL) {
            int length = strlen(token);
            if (length > MAX_WORD_LENGTH - 1) {
                length = MAX_WORD_LENGTH - 1;
            }
            strncpy(word, token, length);
            word[length] = '\0';

            int i;
            for (i = 0; i < wordCount; i++) {
                if (strcmp(word, wordCounts[i].word) == 0) {
                    wordCounts[i].count++;
                    break;
                }
            }

            if (i == wordCount) {
                if (wordCount >= MAX_WORD_COUNT - 1) {
                    printf("Warning: Reached maximum number of unique words.\n");
                    break;
                }

                strcpy(wordCounts[wordCount].word, word);
                wordCounts[wordCount].count = 1;
                wordCount++;
            }

            token = strtok(NULL, " ");
        }
    }

    fclose(logFile);

    qsort(wordCounts, wordCount, sizeof(WordCount), compareWords);

    printf("Word count:\n");
    for (int i = 0; i < wordCount; i++) {
        printf("%s: %d\n", wordCounts[i].word, wordCounts[i].count);
    }

    return 0;
}