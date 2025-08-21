//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_TYPES 3

typedef enum {
    INFO,
    WARNING,
    ERROR,
    UNKNOWN
} LogType;

typedef struct {
    char *logType[MAX_LOG_TYPES];
    int count[MAX_LOG_TYPES];
} LogSummary;

void initializeLogSummary(LogSummary *summary) {
    summary->logType[INFO] = "INFO";
    summary->logType[WARNING] = "WARNING";
    summary->logType[ERROR] = "ERROR";
    
    for (int i = 0; i < MAX_LOG_TYPES; i++) {
        summary->count[i] = 0;
    }
}

LogType classifyLog(const char *line) {
    if (strstr(line, "INFO")) {
        return INFO;
    } else if (strstr(line, "WARNING")) {
        return WARNING;
    } else if (strstr(line, "ERROR")) {
        return ERROR;
    }
    return UNKNOWN;
}

void parseLogFile(const char *filename, LogSummary *summary) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        LogType type = classifyLog(line);
        if (type != UNKNOWN) {
            summary->count[type]++;
        }
    }
    
    fclose(file);
}

void printLogSummary(const LogSummary *summary) {
    printf("Log Summary:\n");
    for (int i = 0; i < MAX_LOG_TYPES; i++) {
        printf("%s: %d\n", summary->logType[i], summary->count[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    LogSummary summary;
    initializeLogSummary(&summary);
    parseLogFile(argv[1], &summary);
    printLogSummary(&summary);

    return EXIT_SUCCESS;
}