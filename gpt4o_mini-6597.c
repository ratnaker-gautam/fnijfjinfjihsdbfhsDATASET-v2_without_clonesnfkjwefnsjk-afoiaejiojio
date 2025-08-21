//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_BUFFER_SIZE 1024
#define MAX_LOG_FILES 10
#define MAX_LOG_ENTRIES 100

typedef struct {
    char timestamp[20];
    char message[LOG_BUFFER_SIZE];
} LogEntry;

typedef struct {
    LogEntry entries[MAX_LOG_ENTRIES];
    int count;
} LogFile;

LogFile logFiles[MAX_LOG_FILES];
int logFileCount = 0;

void logCurrentTime(char* buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

void addLogEntry(int fileIndex, const char* message) {
    if (fileIndex < 0 || fileIndex >= logFileCount) {
        printf("Invalid log file index.\n");
        return;
    }

    LogFile* logFile = &logFiles[fileIndex];

    if (logFile->count < MAX_LOG_ENTRIES) {
        logCurrentTime(logFile->entries[logFile->count].timestamp, sizeof(logFile->entries[logFile->count].timestamp));
        strncpy(logFile->entries[logFile->count].message, message, LOG_BUFFER_SIZE - 1);
        logFile->entries[logFile->count].message[LOG_BUFFER_SIZE - 1] = '\0'; // null terminate
        logFile->count++;
    } else {
        printf("Log file is full!\n");
    }
}

void createLogFile() {
    if (logFileCount < MAX_LOG_FILES) {
        logFiles[logFileCount].count = 0;
        logFileCount++;
    } else {
        printf("Maximum number of log files reached.\n");
    }
}

void displayLogFile(int fileIndex) {
    if (fileIndex < 0 || fileIndex >= logFileCount) {
        printf("Invalid log file index.\n");
        return;
    }

    LogFile* logFile = &logFiles[fileIndex];
    printf("Log File %d:\n", fileIndex);
    for (int i = 0; i < logFile->count; i++) {
        printf("[%s] %s\n", logFile->entries[i].timestamp, logFile->entries[i].message);
    }
}

void searchLogFile(int fileIndex, const char* searchTerm) {
    if (fileIndex < 0 || fileIndex >= logFileCount) {
        printf("Invalid log file index.\n");
        return;
    }

    LogFile* logFile = &logFiles[fileIndex];
    printf("Searching for '%s' in Log File %d:\n", searchTerm, fileIndex);
    int found = 0;

    for (int i = 0; i < logFile->count; i++) {
        if (strstr(logFile->entries[i].message, searchTerm)) {
            found = 1;
            printf("[%s] %s\n", logFile->entries[i].timestamp, logFile->entries[i].message);
        }
    }

    if (!found) {
        printf("No entries found containing '%s'.\n", searchTerm);
    }
}

void deleteLogEntry(int fileIndex, int entryIndex) {
    if (fileIndex < 0 || fileIndex >= logFileCount) {
        printf("Invalid log file index.\n");
        return;
    }

    LogFile* logFile = &logFiles[fileIndex];

    if (entryIndex < 0 || entryIndex >= logFile->count) {
        printf("Invalid log entry index.\n");
        return;
    }

    for (int i = entryIndex; i < logFile->count - 1; i++) {
        logFile->entries[i] = logFile->entries[i + 1];
    }
    logFile->count--;
    printf("Log entry %d deleted from Log File %d.\n", entryIndex, fileIndex);
}

int main() {
    createLogFile();
    addLogEntry(0, "Started the application");
    addLogEntry(0, "User logged in");
    addLogEntry(0, "Error: Unable to connect to database");
    addLogEntry(0, "User logged out");

    displayLogFile(0);
    
    searchLogFile(0, "User");
    
    deleteLogEntry(0, 2); // delete the error entry
    printf("\nAfter deletion:\n");
    displayLogFile(0);
    
    return 0;
}