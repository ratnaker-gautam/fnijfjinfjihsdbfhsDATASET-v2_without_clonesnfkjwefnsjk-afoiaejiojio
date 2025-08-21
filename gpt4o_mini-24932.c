//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LINE_LENGTH 256
#define MAX_TIMESTAMP_LENGTH 20
#define MAX_LOG_TYPE_LENGTH 15
#define MAX_LOG_MESSAGE_LENGTH 200
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char timestamp[MAX_TIMESTAMP_LENGTH];
    char logType[MAX_LOG_TYPE_LENGTH];
    char message[MAX_LOG_MESSAGE_LENGTH];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;

void parseLogLine(const char* line) {
    if (logCount >= MAX_LOG_ENTRIES) {
        printf("Log entry limit reached. Skipping further entries.\n");
        return;
    }

    char* token = strtok((char*) line, " ");
    if (token) {
        strncpy(logEntries[logCount].timestamp, token, MAX_TIMESTAMP_LENGTH);
    }

    token = strtok(NULL, " ");
    if (token) {
        strncpy(logEntries[logCount].logType, token, MAX_LOG_TYPE_LENGTH);
    }

    token = strtok(NULL, "\n");
    if (token) {
        strncpy(logEntries[logCount].message, token, MAX_LOG_MESSAGE_LENGTH);
    }

    logCount++;
}

void printLogSummary() {
    printf("\nLog Summary:\n");
    printf("%-20s %-15s %s\n", "Timestamp", "Log Type", "Message");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < logCount; i++) {
        printf("%-20s %-15s %s\n", logEntries[i].timestamp, logEntries[i].logType, logEntries[i].message);
    }
}

void filterLogEntries(char* filterType) {
    printf("\nFiltered Log Entries for type '%s':\n", filterType);
    printf("%-20s %-15s %s\n", "Timestamp", "Log Type", "Message");
    printf("----------------------------------------------------\n");

    for (int i = 0; i < logCount; i++) {
        if (strcmp(logEntries[i].logType, filterType) == 0) {
            printf("%-20s %-15s %s\n", logEntries[i].timestamp, logEntries[i].logType, logEntries[i].message);
        }
    }
}

void saveLogsToFile(FILE* file) {
    for (int i = 0; i < logCount; i++) {
        fprintf(file, "%s %s %s\n", logEntries[i].timestamp, logEntries[i].logType, logEntries[i].message);
    }
    printf("Logs saved to file successfully.\n");
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <log_file.txt>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE* logFile = fopen(argv[1], "r");
    if (!logFile) {
        perror("Error opening log file");
        return EXIT_FAILURE;
    }

    char line[MAX_LOG_LINE_LENGTH];
    while (fgets(line, sizeof(line), logFile)) {
        parseLogLine(line);
    }
    fclose(logFile);

    printLogSummary();

    char filterType[MAX_LOG_TYPE_LENGTH];
    printf("\nEnter log type to filter (INFO, WARNING, ERROR): ");
    scanf("%s", filterType);
    filterLogEntries(filterType);

    FILE* outputFile = fopen("filtered_logs.txt", "w");
    if (outputFile) {
        saveLogsToFile(outputFile);
        fclose(outputFile);
    } else {
        perror("Error saving logs to file");
    }

    return EXIT_SUCCESS;
}