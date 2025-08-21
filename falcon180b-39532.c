//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_SIZE 1000000
#define MAX_WORD_SIZE 50

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

typedef struct {
    WordCount* words;
    int size;
} WordList;

void readLog(char* logFile, WordList* wordList) {
    FILE* log = fopen(logFile, "r");
    if (log == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    char line[MAX_LOG_SIZE];
    while (fgets(line, MAX_LOG_SIZE, log)!= NULL) {
        char* token = strtok(line, ".,!?;:");
        while (token!= NULL) {
            int len = strlen(token);
            if (len > MAX_WORD_SIZE) {
                len = MAX_WORD_SIZE;
            }
            strncpy(wordList->words[wordList->size - 1].word, token, len);
            wordList->words[wordList->size - 1].word[len] = '\0';
            wordList->words[wordList->size - 1].count++;
            token = strtok(NULL, ".,!?;:");
        }
    }

    fclose(log);
}

void printWordCounts(WordList* wordList) {
    printf("Word\tCount\n");
    for (int i = 0; i < wordList->size; i++) {
        printf("%s\t%d\n", wordList->words[i].word, wordList->words[i].count);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    WordList wordList = {0};

    readLog(argv[1], &wordList);
    printWordCounts(&wordList);

    return 0;
}