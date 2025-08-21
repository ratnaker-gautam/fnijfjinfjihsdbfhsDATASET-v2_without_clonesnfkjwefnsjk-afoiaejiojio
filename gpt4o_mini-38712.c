//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256

// Structure to represent log entries 
typedef struct {
    char timestamp[20];
    char level[10];
    char message[100];
} LogEntry;

// Function to print log entry
void printLogEntry(LogEntry log) {
    printf("[%s] [%s]: %s\n", log.timestamp, log.level, log.message);
}

// Function to parse a line of the log file into a LogEntry structure
int parseLogLine(char *line, LogEntry *log) {
    char *token;

    // Getting the timestamp
    token = strtok(line, " ");
    if (token == NULL) return 0;
    strcpy(log->timestamp, token);

    // Getting the log level
    token = strtok(NULL, " ");
    if (token == NULL) return 0;
    strcpy(log->level, token);

    // Getting the log message
    token = strtok(NULL, "");
    if (token == NULL) return 0;
    strcpy(log->message, token);

    return 1;
}

// Function to analyze log entries based on the log level
void analyzeLogs(LogEntry *logs, int count) {
    int errorCount = 0, warningCount = 0, infoCount = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(logs[i].level, "ERROR") == 0) {
            errorCount++;
        } else if (strcmp(logs[i].level, "WARNING") == 0) {
            warningCount++;
        } else if (strcmp(logs[i].level, "INFO") == 0) {
            infoCount++;
        }
    }

    printf("\nLog Analysis:\n");
    printf("Total ERROR logs: %d\n", errorCount);
    printf("Total WARNING logs: %d\n", warningCount);
    printf("Total INFO logs: %d\n", infoCount);
}

// Main function to read the log file and perform analysis
int main(int argc, char *argv[]) {
    FILE *logFile;
    char line[MAX_LINE_LENGTH];
    LogEntry logs[100];  // Assuming max 100 log entries
    int logCount = 0;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    logFile = fopen(argv[1], "r");
    if (logFile == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Reading the log file line by line
    while (fgets(line, sizeof(line), logFile)) {
        if (parseLogLine(line, &logs[logCount])) {
            printLogEntry(logs[logCount]);
            logCount++;
        }
    }

    fclose(logFile);

    // Analyzing the logs after reading
    analyzeLogs(logs, logCount);

    return EXIT_SUCCESS;
}