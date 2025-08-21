//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1024
#define LOG_ENTRY_SIZE 256

typedef enum {
    INFO,
    WARNING,
    ERROR,
    DEBUG
} LogSeverity;

const char *severityToString(LogSeverity severity) {
    switch (severity) {
        case INFO: return "INFO";
        case WARNING: return "WARNING";
        case ERROR: return "ERROR";
        case DEBUG: return "DEBUG";
        default: return "UNKNOWN";
    }
}

typedef struct {
    time_t timestamp;
    LogSeverity severity;
    char message[LOG_ENTRY_SIZE];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_SIZE];
    int size;
} Log;

void initLog(Log *log) {
    log->size = 0;
}

void addLogEntry(Log *log, LogSeverity severity, const char *message) {
    if (log->size < MAX_LOG_SIZE) {
        LogEntry entry;
        entry.timestamp = time(NULL);
        entry.severity = severity;
        strncpy(entry.message, message, LOG_ENTRY_SIZE - 1);
        entry.message[LOG_ENTRY_SIZE - 1] = '\0';

        log->entries[log->size++] = entry;
    } else {
        printf("Log is full! Cannot add entry.\n");
    }
}

void printLog(const Log *log) {
    for (int i = 0; i < log->size; i++) {
        LogEntry entry = log->entries[i];
        char timeBuffer[25];
        struct tm *tm_info = localtime(&entry.timestamp);
        
        strftime(timeBuffer, 25, "%Y-%m-%d %H:%M:%S", tm_info);
        printf("[%s] [%s] %s\n", timeBuffer, severityToString(entry.severity), entry.message);
    }
}

void searchLog(const Log *log, const char *keyword) {
    int found = 0;
    for (int i = 0; i < log->size; i++) {
        if (strstr(log->entries[i].message, keyword) != NULL) {
            found = 1;
            LogEntry entry = log->entries[i];
            char timeBuffer[25];
            struct tm *tm_info = localtime(&entry.timestamp);
            
            strftime(timeBuffer, 25, "%Y-%m-%d %H:%M:%S", tm_info);
            printf("[%s] [%s] %s\n", timeBuffer, severityToString(entry.severity), entry.message);
        }
    }
    
    if (!found) {
        printf("No log entries found containing the keyword: %s\n", keyword);
    }
}

int main() {
    Log log;
    initLog(&log);

    addLogEntry(&log, INFO, "System initialized.");
    addLogEntry(&log, DEBUG, "Debugging system performance.");
    addLogEntry(&log, WARNING, "Low memory warning.");
    addLogEntry(&log, ERROR, "Unable to connect to database.");
    addLogEntry(&log, INFO, "User logged in.");
    addLogEntry(&log, DEBUG, "User credentials validated.");
    addLogEntry(&log, ERROR, "File not found.");
    addLogEntry(&log, WARNING, "Disk space running low.");
    
    printf("Complete Log:\n");
    printLog(&log);

    char keyword[50];
    printf("\nEnter a keyword to search in the logs: ");
    scanf("%49s", keyword);
    
    printf("\nSearch Results for '%s':\n", keyword);
    searchLog(&log, keyword);

    return 0;
}