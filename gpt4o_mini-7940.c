//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define LOG_LEVEL_COUNT 3

typedef enum {
    INFO,
    WARNING,
    ERROR,
    UNKNOWN
} LogLevel;

const char *logLevelStrings[] = {
    "INFO",
    "WARNING",
    "ERROR",
    "UNKNOWN"
};

LogLevel getLogLevel(const char *levelStr) {
    if (strcmp(levelStr, "INFO") == 0) {
        return INFO;
    } else if (strcmp(levelStr, "WARNING") == 0) {
        return WARNING;
    } else if (strcmp(levelStr, "ERROR") == 0) {
        return ERROR;
    }
    return UNKNOWN;
}

void analyzeLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int counts[LOG_LEVEL_COUNT] = {0};

    while (fgets(line, sizeof(line), file)) {
        char level[10];
        if (sscanf(line, "%9s", level) == 1) {
            LogLevel logLevel = getLogLevel(level);
            if (logLevel != UNKNOWN) {
                counts[logLevel]++;
            }
        }
    }

    fclose(file);

    printf("Log Analysis Summary:\n");
    for (int i = 0; i < LOG_LEVEL_COUNT; i++) {
        printf("%s: %d\n", logLevelStrings[i], counts[i]);
    }
}

void printUsage(const char *programName) {
    fprintf(stderr, "Usage: %s <logfile>\n", programName);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printUsage(argv[0]);
        return EXIT_FAILURE;
    }

    analyzeLogFile(argv[1]);
    return EXIT_SUCCESS;
}