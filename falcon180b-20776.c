//Falcon-180B DATASET v1.0 Category: System event logger ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_LOG_ENTRY_SIZE 256

// Log entry structure
typedef struct {
    char message[MAX_LOG_ENTRY_SIZE];
    time_t timestamp;
} LogEntry;

// Log structure
typedef struct {
    LogEntry entries[MAX_LOG_SIZE];
    int entryCount;
} Log;

// Function prototypes
void logInit(Log* log);
int logAddEntry(Log* log, const char* message);
void logPrint(const Log* log);

// Main function
int main() {
    Log log;
    logInit(&log);

    // Example usage
    logAddEntry(&log, "Program started.");
    logAddEntry(&log, "Some event occurred.");
    logAddEntry(&log, "Another event occurred.");

    logPrint(&log);

    return 0;
}

// Initialize log
void logInit(Log* log) {
    log->entryCount = 0;
}

// Add entry to log
int logAddEntry(Log* log, const char* message) {
    if (log->entryCount >= MAX_LOG_SIZE) {
        return -1;
    }

    strncpy(log->entries[log->entryCount].message, message, MAX_LOG_ENTRY_SIZE);
    log->entries[log->entryCount].timestamp = time(NULL);
    log->entryCount++;

    return 0;
}

// Print log
void logPrint(const Log* log) {
    printf("Log:\n");
    for (int i = 0; i < log->entryCount; i++) {
        printf("  %s (%ld)\n", log->entries[i].message, log->entries[i].timestamp);
    }
}