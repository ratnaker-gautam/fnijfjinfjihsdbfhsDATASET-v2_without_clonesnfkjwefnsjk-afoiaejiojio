//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define LOG_TYPE_COUNT 3

typedef enum {
    INFO,
    WARN,
    ERROR,
    UNKNOWN
} LogType;

typedef struct {
    int infoCount;
    int warnCount;
    int errorCount;
} LogSummary;

LogType identifyLogType(const char *line) {
    if (strstr(line, "INFO")) {
        return INFO;
    } else if (strstr(line, "WARN")) {
        return WARN;
    } else if (strstr(line, "ERROR")) {
        return ERROR;
    }
    return UNKNOWN;
}

void updateLogSummary(LogSummary *summary, LogType type) {
    switch (type) {
        case INFO:
            summary->infoCount++;
            break;
        case WARN:
            summary->warnCount++;
            break;
        case ERROR:
            summary->errorCount++;
            break;
        default:
            break;
    }
}

void printLogSummary(const LogSummary *summary) {
    printf("Log Summary:\n");
    printf("INFO: %d\n", summary->infoCount);
    printf("WARN: %d\n", summary->warnCount);
    printf("ERROR: %d\n", summary->errorCount);
}

void analyzeLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    LogSummary summary = {0, 0, 0};
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        LogType type = identifyLogType(line);
        updateLogSummary(&summary, type);
    }

    fclose(file);
    printLogSummary(&summary);
}

void displayUsage(const char *programName) {
    printf("Usage: %s <logfile>\n", programName);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        displayUsage(argv[0]);
        return EXIT_FAILURE;
    }

    analyzeLogFile(argv[1]);

    return EXIT_SUCCESS;
}