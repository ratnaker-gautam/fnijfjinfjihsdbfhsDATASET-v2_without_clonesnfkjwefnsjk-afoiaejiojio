//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LOG_FILE_SIZE 1000000 // 1 MB
#define MAX_WORD_LENGTH 50
#define MAX_NUM_WORDS 10000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;
    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *logFile;
    char line[MAX_LOG_FILE_SIZE];
    char *token;
    WordCount words[MAX_NUM_WORDS];
    int numWords = 0;
    int i;

    logFile = fopen("logfile.txt", "r");

    if (logFile == NULL) {
        printf("Error: could not open log file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LOG_FILE_SIZE, logFile)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (numWords >= MAX_NUM_WORDS) {
                printf("Error: too many words in log file.\n");
                exit(1);
            }
            strcpy(words[numWords].word, token);
            words[numWords].count = 1;
            numWords++;
            token = strtok(NULL, " ");
        }
    }

    fclose(logFile);

    qsort(words, numWords, sizeof(WordCount), compareWords);

    printf("Log Analysis:\n");
    for (i = 0; i < numWords; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}