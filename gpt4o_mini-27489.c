//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_LEVEL_LENGTH 10

typedef struct {
    char logLevel[MAX_LOG_LEVEL_LENGTH];
    int count;
} LogLevelCount;

void analyzeLogFile(const char *filename);
void updateLogLevelCount(LogLevelCount *logCounts, int *totalLogs, const char *logLevel);
void printSummary(const LogLevelCount *logCounts, int totalLogs);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    analyzeLogFile(argv[1]);

    return EXIT_SUCCESS;
}

void analyzeLogFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    LogLevelCount logCounts[3] = {
        {"INFO", 0},
        {"WARN", 0},
        {"ERROR", 0}
    };
    int totalLogs = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        char *logLevel = strtok(line, " ");
        if (logLevel != NULL) {
            updateLogLevelCount(logCounts, &totalLogs, logLevel);
        }
    }

    fclose(file);
    printSummary(logCounts, totalLogs);
}

void updateLogLevelCount(LogLevelCount *logCounts, int *totalLogs, const char *logLevel) {
    for (int i = 0; i < 3; i++) {
        if (strcmp(logCounts[i].logLevel, logLevel) == 0) {
            logCounts[i].count++;
            (*totalLogs)++;
            break;
        }
    }
}

void printSummary(const LogLevelCount *logCounts, int totalLogs) {
    printf("Log Summary:\n");
    printf("------------------------------------------------\n");
    for (int i = 0; i < 3; i++) {
        float percentage = ((float)logCounts[i].count / totalLogs) * 100;
        printf("%s: %d (%.2f%%)\n", logCounts[i].logLevel, logCounts[i].count, percentage);
    }
    printf("Total Logs: %d\n", totalLogs);
    printf("------------------------------------------------\n");
}