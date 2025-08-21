//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000

typedef struct {
    time_t timestamp;
    char logLevel[10];
    char message[MAX_LINE_LENGTH];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} LogFile;

void initializeLogFile(LogFile *logFile) {
    logFile->count = 0;
}

void addLogEntry(LogFile *logFile, const char *logLevel, const char *message) {
    if (logFile->count < MAX_LOG_ENTRIES) {
        LogEntry *entry = &logFile->entries[logFile->count++];
        entry->timestamp = time(NULL);
        strncpy(entry->logLevel, logLevel, sizeof(entry->logLevel) - 1);
        entry->logLevel[sizeof(entry->logLevel) - 1] = '\0';
        strncpy(entry->message, message, sizeof(entry->message) - 1);
        entry->message[sizeof(entry->message) - 1] = '\0';
    } else {
        fprintf(stderr, "Log file is full; cannot add more entries.\n");
    }
}

void printLogEntry(const LogEntry *entry) {
    char timeBuffer[26];
    struct tm* tm_info;

    tm_info = localtime(&entry->timestamp);
    strftime(timeBuffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);

    printf("[%s] %s: %s\n", timeBuffer, entry->logLevel, entry->message);
}

void printLogFile(const LogFile *logFile) {
    for (int i = 0; i < logFile->count; i++) {
        printLogEntry(&logFile->entries[i]);
    }
}

void filterLogEntriesByLevel(const LogFile *logFile, const char *level) {
    printf("\nFiltered log entries with level %s:\n", level);
    for (int i = 0; i < logFile->count; i++) {
        if (strcmp(logFile->entries[i].logLevel, level) == 0) {
            printLogEntry(&logFile->entries[i]);
        }
    }
}

void writeLogToFile(const LogFile *logFile, const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for writing.\n", filename);
        return;
    }

    for (int i = 0; i < logFile->count; i++) {
        char timeBuffer[26];
        struct tm* tm_info;
        tm_info = localtime(&logFile->entries[i].timestamp);
        strftime(timeBuffer, 26, "%Y-%m-%d %H:%M:%S", tm_info);
        fprintf(file, "[%s] %s: %s\n", timeBuffer, logFile->entries[i].logLevel,
                logFile->entries[i].message);
    }

    fclose(file);
}

int main() {
    LogFile logFile;
    initializeLogFile(&logFile);

    // Simulating log entries
    addLogEntry(&logFile, "INFO", "Application started.");
    addLogEntry(&logFile, "DEBUG", "Debugging application.");
    addLogEntry(&logFile, "WARNING", "Low memory warning.");
    addLogEntry(&logFile, "ERROR", "File not found.");
    addLogEntry(&logFile, "INFO", "Application terminated normally.");

    // Print all log entries
    printf("All log entries:\n");
    printLogFile(&logFile);

    // Filter log entries by level
    filterLogEntriesByLevel(&logFile, "ERROR");
    
    // Write log entries to a file
    writeLogToFile(&logFile, "application_log.txt");
    
    printf("\nLog entries written to application_log.txt.\n");

    return 0;
}