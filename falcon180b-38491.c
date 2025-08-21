//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000000
#define MAX_WORD_SIZE 100

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

int compareWords(const void *a, const void *b) {
    WordCount *wordA = (WordCount *)a;
    WordCount *wordB = (WordCount *)b;

    return strcmp(wordA->word, wordB->word);
}

int main() {
    FILE *logFile = fopen("logfile.txt", "r");
    char log[MAX_LOG_SIZE];
    int logSize = 0;

    if (logFile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    while (fgets(log + logSize, MAX_LOG_SIZE - logSize, logFile)!= NULL) {
        logSize += strlen(log + logSize);
    }

    fclose(logFile);

    char *tokens[MAX_LOG_SIZE];
    int numTokens = 0;

    char *logCopy = strdup(log);
    char *token = strtok(logCopy, " ");

    while (token!= NULL) {
        if (numTokens == MAX_LOG_SIZE) {
            printf("Too many tokens in log file.\n");
            free(logCopy);
            return 1;
        }

        tokens[numTokens++] = token;
        token = strtok(NULL, " ");
    }

    qsort(tokens, numTokens, sizeof(char *), compareWords);

    for (int i = 0; i < numTokens; i++) {
        printf("%s: %d\n", tokens[i], 1);
    }

    free(logCopy);
    return 0;
}