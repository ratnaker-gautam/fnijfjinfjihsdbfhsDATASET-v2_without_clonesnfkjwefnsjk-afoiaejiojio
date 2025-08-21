//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define TIMESTAMP_LEN 20
#define LOG_LINE_LEN 256

typedef struct {
    char timestamp[TIMESTAMP_LEN];
    char severity[10];
    char message[LOG_LINE_LEN];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} Log;

void initializeLog(Log *log) {
    log->count = 0;
}

void addLogEntry(Log *log, const char *severity, const char *message) {
    if (log->count >= MAX_LOG_ENTRIES) {
        printf("Log is full, cannot add new entries.\n");
        return;
    }

    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);

    strftime(log->entries[log->count].timestamp, TIMESTAMP_LEN, "%Y-%m-%d %H:%M:%S", tm_info);
    strncpy(log->entries[log->count].severity, severity, sizeof(log->entries[log->count].severity) - 1);
    strncpy(log->entries[log->count].message, message, sizeof(log->entries[log->count].message) - 1);
    
    log->count++;
}

void printLogEntries(const Log *log) {
    for (int i = 0; i < log->count; i++) {
        printf("[%s] %s: %s\n", log->entries[i].timestamp, log->entries[i].severity, log->entries[i].message);
    }
}

void filterLogEntriesBySeverity(const Log *log, const char *severity) {
    printf("Log entries with severity '%s':\n", severity);
    for (int i = 0; i < log->count; i++) {
        if (strcmp(log->entries[i].severity, severity) == 0) {
            printf("[%s] %s: %s\n", log->entries[i].timestamp, log->entries[i].severity, log->entries[i].message);
        }
    }
}

void saveLogToFile(const Log *log, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        fprintf(stderr, "Error opening file for writing: %s\n", filename);
        return;
    }

    for (int i = 0; i < log->count; i++) {
        fprintf(file, "[%s] %s: %s\n", log->entries[i].timestamp, log->entries[i].severity, log->entries[i].message);
    }
    
    fclose(file);
    printf("Log saved to %s successfully.\n", filename);
}

void readLogFromFile(Log *log, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error opening file for reading: %s\n", filename);
        return;
    }

    char line[LOG_LINE_LEN + TIMESTAMP_LEN + 10];
    while (fgets(line, sizeof(line), file) && log->count < MAX_LOG_ENTRIES) {
        sscanf(line, "[%[^]]] %[^:]: %[^\n]", log->entries[log->count].timestamp, log->entries[log->count].severity, log->entries[log->count].message);
        log->count++;
    }

    fclose(file);
    printf("Log loaded from %s successfully. %d entries processed.\n", filename, log->count);
}

int main() {
    Log myLog;
    initializeLog(&myLog);

    addLogEntry(&myLog, "INFO", "Application started.");
    addLogEntry(&myLog, "WARN", "Low disk space.");
    addLogEntry(&myLog, "ERROR", "Failed to open configuration file.");
    addLogEntry(&myLog, "INFO", "Configuration loaded successfully.");
    
    printLogEntries(&myLog);
    filterLogEntriesBySeverity(&myLog, "INFO");

    saveLogToFile(&myLog, "logfile.txt");
    
    Log newLog;
    initializeLog(&newLog);
    readLogFromFile(&newLog, "logfile.txt");

    printf("\nNew log entries:\n");
    printLogEntries(&newLog);

    return 0;
}