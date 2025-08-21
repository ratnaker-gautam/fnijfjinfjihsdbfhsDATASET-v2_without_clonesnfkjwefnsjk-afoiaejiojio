//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000000 // maximum size of log file in bytes
#define MAX_LOG_LINES 1000000 // maximum number of log lines to analyze

struct LogLine {
    char line[1024]; // log line text
    int lineNumber; // line number in the log file
};

void readLogFile(FILE *logFile, struct LogLine *logLines, int *logLinesCount) {
    char line[1024];
    int lineNumber = 1;
    while (fgets(line, sizeof(line), logFile)!= NULL) {
        if (*logLinesCount >= MAX_LOG_LINES) {
            break;
        }
        strcpy(logLines[*logLinesCount].line, line);
        logLines[*logLinesCount].lineNumber = lineNumber;
        (*logLinesCount)++;
        lineNumber++;
    }
}

void analyzeLogFile(struct LogLine *logLines, int logLinesCount) {
    int errorCount = 0;
    int warningCount = 0;
    int successCount = 0;
    for (int i = 0; i < logLinesCount; i++) {
        if (strstr(logLines[i].line, "ERROR")!= NULL) {
            errorCount++;
        } else if (strstr(logLines[i].line, "WARNING")!= NULL) {
            warningCount++;
        } else {
            successCount++;
        }
    }
    printf("Error count: %d\n", errorCount);
    printf("Warning count: %d\n", warningCount);
    printf("Success count: %d\n", successCount);
}

int main() {
    FILE *logFile = fopen("log.txt", "r");
    if (logFile == NULL) {
        printf("Error: could not open log file\n");
        return 1;
    }
    int logLinesCount = 0;
    struct LogLine logLines[MAX_LOG_LINES];
    readLogFile(logFile, logLines, &logLinesCount);
    fclose(logFile);
    analyzeLogFile(logLines, logLinesCount);
    return 0;
}