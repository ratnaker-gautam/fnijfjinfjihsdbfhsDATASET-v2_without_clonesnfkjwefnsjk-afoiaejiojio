//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LINES 1000
#define LOG_LINE_LENGTH 256

typedef struct {
    time_t timestamp;
    char severity[10];
    char message[LOG_LINE_LENGTH];
} LogEntry;

void parseLogLine(char *line, LogEntry *entry) {
    char timeString[20];
    sscanf(line, "%19s %9s %[^\n]", timeString, entry->severity, entry->message);
    struct tm tm;
    strptime(timeString, "%Y-%m-%d %H:%M:%S", &tm);
    entry->timestamp = mktime(&tm);
}

void filterLogs(LogEntry *entries, int count, const char *severityFilter, const char *keyword) {
    printf("\nFiltered Logs:\n");
    for (int i = 0; i < count; i++) {
        if ((severityFilter == NULL || strcmp(entries[i].severity, severityFilter) == 0) &&
            (keyword == NULL || strstr(entries[i].message, keyword) != NULL)) {
            char timeBuffer[20];
            strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", localtime(&entries[i].timestamp));
            printf("[%s] [%s] %s\n", timeBuffer, entries[i].severity, entries[i].message);
        }
    }
}

void displayLogStats(LogEntry *entries, int count) {
    int criticalCount = 0, warningCount = 0, infoCount = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(entries[i].severity, "CRITICAL") == 0) criticalCount++;
        else if (strcmp(entries[i].severity, "WARNING") == 0) warningCount++;
        else if (strcmp(entries[i].severity, "INFO") == 0) infoCount++;
    }

    printf("\nLog Stats:\n");
    printf("CRITICAL: %d\n", criticalCount);
    printf("WARNING: %d\n", warningCount);
    printf("INFO: %d\n", infoCount);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <log_file> [severity] [keyword]\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *logFile = fopen(argv[1], "r");
    if (!logFile) {
        perror("Failed to open log file");
        return EXIT_FAILURE;
    }

    LogEntry logEntries[MAX_LOG_LINES];
    int logCount = 0;

    char line[LOG_LINE_LENGTH];
    while (fgets(line, sizeof(line), logFile) && logCount < MAX_LOG_LINES) {
        parseLogLine(line, &logEntries[logCount]);
        logCount++;
    }
    fclose(logFile);

    const char *severityFilter = (argc > 2) ? argv[2] : NULL;
    const char *keyword = (argc > 3) ? argv[3] : NULL;

    filterLogs(logEntries, logCount, severityFilter, keyword);
    displayLogStats(logEntries, logCount);

    printf("\n--- Analyzer shutting down. Initiating system reboot... ---\n");
    return EXIT_SUCCESS;
}