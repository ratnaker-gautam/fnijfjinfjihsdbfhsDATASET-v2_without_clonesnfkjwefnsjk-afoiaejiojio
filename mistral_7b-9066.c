//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#include <time.h>

#define MAX_LINE_LENGTH 4096
#define NUM_BUCKETS 10

typedef struct {
    char key[32];
    int count;
} TLogEntry;

void processLine(char line[], TLogEntry logEntries[]) {
    int index = 0;
    char token[32];
    int tokenLen = 0;
    bool keyFound = false;

    char *tokenizer = strtok(line, " ");
    while (tokenizer != NULL) {
        tokenLen = strlen(tokenizer);
        strncpy(token, tokenizer, tokenLen);
        token[tokenLen] = '\0';

        for (index = 0; index < NUM_BUCKETS; index++) {
            if (strcmp(logEntries[index].key, token) == 0) {
                keyFound = true;
                logEntries[index].count++;
                break;
            }
        }

        if (!keyFound) {
            if (index == NUM_BUCKETS) {
                TLogEntry newEntry = { token, 1 };
                for (index = 0; index < NUM_BUCKETS; index++) {
                    if (logEntries[index].count < newEntry.count) {
                        memmove(&logEntries[index + 1], &logEntries[index], sizeof(TLogEntry));
                        logEntries[index] = newEntry;
                        break;
                    }
                }
            }
        }

        tokenizer = strtok(NULL, " ");
    }
}

int main() {
    TLogEntry logEntries[NUM_BUCKETS] = { { "" }, { 0 } };
    FILE *logFile;
    char line[MAX_LINE_LENGTH];

    logFile = fopen("logfile.log", "r");
    if (logFile == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), logFile) != NULL) {
        processLine(line, logEntries);
    }

    fclose(logFile);

    printf("Log Analysis Report:\n");
    for (int index = 0; index < NUM_BUCKETS; index++) {
        printf("%s: %d\n", logEntries[index].key, logEntries[index].count);
    }

    return EXIT_SUCCESS;
}