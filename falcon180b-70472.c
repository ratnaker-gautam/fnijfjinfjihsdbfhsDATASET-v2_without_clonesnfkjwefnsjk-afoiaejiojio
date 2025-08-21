//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 10000
#define MAX_LINE_SIZE 512
#define MAX_WORD_SIZE 64
#define MAX_WORD_COUNT 100

typedef struct {
    char word[MAX_WORD_SIZE];
    int count;
} WordCount;

typedef struct {
    char line[MAX_LINE_SIZE];
    int lineNumber;
} LogLine;

typedef struct {
    LogLine logLines[MAX_LOG_SIZE];
    int currentLineNumber;
} LogFile;

void initLogFile(LogFile* logFile) {
    logFile->currentLineNumber = 0;
}

void writeLogLine(LogFile* logFile, const char* line) {
    if (logFile->currentLineNumber >= MAX_LOG_SIZE) {
        printf("Error: Log file is full.\n");
        return;
    }

    strncpy(logFile->logLines[logFile->currentLineNumber].line, line, MAX_LINE_SIZE);
    logFile->logLines[logFile->currentLineNumber].lineNumber = logFile->currentLineNumber + 1;

    logFile->currentLineNumber++;
}

void countWords(LogFile* logFile, const char* word) {
    WordCount wordCount;
    memset(&wordCount, 0, sizeof(WordCount));

    for (int i = 0; i < logFile->currentLineNumber; i++) {
        LogLine logLine = logFile->logLines[i];
        char* line = logLine.line;
        int lineLength = strlen(line);

        char* token = strtok(line, " ");
        while (token!= NULL) {
            if (strcasecmp(token, word) == 0) {
                wordCount.count++;
            }

            token = strtok(NULL, " ");
        }
    }

    printf("The word '%s' appears %d times in the log file.\n", word, wordCount.count);
}

int main() {
    LogFile logFile;
    initLogFile(&logFile);

    writeLogLine(&logFile, "Hello world!");
    writeLogLine(&logFile, "This is a test.");
    writeLogLine(&logFile, "The quick brown fox jumps over the lazy dog.");

    countWords(&logFile, "the");
    countWords(&logFile, "fox");

    return 0;
}