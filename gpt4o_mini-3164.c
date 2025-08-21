//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define MAX_ENTRIES 1000

typedef struct LogEntry {
    time_t timestamp;
    char level[10];
    char message[MAX_LOG_SIZE];
} LogEntry;

typedef struct Log {
    LogEntry entries[MAX_ENTRIES];
    int count;
} Log;

void initLog(Log* log) {
    log->count = 0;
}

void addLogEntry(Log* log, const char* level, const char* message) {
    if (log->count < MAX_ENTRIES) {
        LogEntry* entry = &log->entries[log->count++];
        entry->timestamp = time(NULL);
        strncpy(entry->level, level, sizeof(entry->level) - 1);
        snprintf(entry->message, sizeof(entry->message), "%s", message);
    }
}

void displayLog(const Log* log) {
    for (int i = 0; i < log->count; i++) {
        struct tm* timeInfo = localtime(&log->entries[i].timestamp);
        char timeBuffer[30];
        strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", timeInfo);
        printf("[%s] %s: %s\n", timeBuffer, log->entries[i].level, log->entries[i].message);
    }
}

void saveLogToFile(const Log* log, const char* filename) {
    FILE* file = fopen(filename, "a");
    if (file) {
        for (int i = 0; i < log->count; i++) {
            struct tm* timeInfo = localtime(&log->entries[i].timestamp);
            char timeBuffer[30];
            strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", timeInfo);
            fprintf(file, "[%s] %s: %s\n", timeBuffer, log->entries[i].level, log->entries[i].message);
        }
        fclose(file);
    } else {
        perror("Unable to open log file");
    }
}

void filterLogByLevel(const Log* log, const char* level) {
    for (int i = 0; i < log->count; i++) {
        if (strcmp(log->entries[i].level, level) == 0) {
            struct tm* timeInfo = localtime(&log->entries[i].timestamp);
            char timeBuffer[30];
            strftime(timeBuffer, sizeof(timeBuffer), "%Y-%m-%d %H:%M:%S", timeInfo);
            printf("[%s] %s: %s\n", timeBuffer, log->entries[i].level, log->entries[i].message);
        }
    }
}

void clearLog(Log* log) {
    log->count = 0;
}

int main() {
    Log appLog;
    initLog(&appLog);

    addLogEntry(&appLog, "INFO", "Application started.");
    addLogEntry(&appLog, "WARNING", "Low disk space warning.");
    addLogEntry(&appLog, "ERROR", "Unable to open configuration file.");
    addLogEntry(&appLog, "INFO", "Configuration loaded successfully.");
    addLogEntry(&appLog, "DEBUG", "Debugging message for further analysis.");
    addLogEntry(&appLog, "INFO", "User logged in.");
    addLogEntry(&appLog, "INFO", "User performed action X.");
    addLogEntry(&appLog, "ERROR", "Failed to process action Y.");
    addLogEntry(&appLog, "INFO", "Application terminated.");

    printf("Full Log:\n");
    displayLog(&appLog);

    printf("\nFiltered Log for ERROR level:\n");
    filterLogByLevel(&appLog, "ERROR");

    saveLogToFile(&appLog, "application.log");
    printf("\nLog saved to application.log\n");

    clearLog(&appLog);
    printf("Log cleared. Current entry count: %d\n", appLog.count);

    return 0;
}