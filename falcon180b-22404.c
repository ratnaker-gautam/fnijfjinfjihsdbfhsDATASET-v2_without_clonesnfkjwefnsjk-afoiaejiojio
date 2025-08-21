//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of log entries
#define LOG_ENTRIES_MAX 1000

// Define the maximum length of a log entry
#define LOG_ENTRY_LENGTH_MAX 1000

// Define the structure of a log entry
typedef struct {
    char message[LOG_ENTRY_LENGTH_MAX];
    time_t timestamp;
} LogEntry;

// Define the structure of the log
typedef struct {
    int numEntries;
    LogEntry entries[LOG_ENTRIES_MAX];
} Log;

// Function to initialize the log
void logInit(Log* log) {
    log->numEntries = 0;
    for (int i = 0; i < LOG_ENTRIES_MAX; i++) {
        strcpy(log->entries[i].message, "");
        log->entries[i].timestamp = 0;
    }
}

// Function to add a log entry
void logAddEntry(Log* log, const char* message) {
    if (log->numEntries >= LOG_ENTRIES_MAX) {
        printf("Error: Log is full.\n");
        return;
    }
    strncpy(log->entries[log->numEntries].message, message, LOG_ENTRY_LENGTH_MAX - 1);
    log->entries[log->numEntries].message[LOG_ENTRY_LENGTH_MAX - 1] = '\0';
    log->entries[log->numEntries].timestamp = time(NULL);
    log->numEntries++;
}

// Function to display the log
void logDisplay(Log* log) {
    printf("Log:\n");
    for (int i = 0; i < log->numEntries; i++) {
        printf("%s - %s\n", ctime(&log->entries[i].timestamp), log->entries[i].message);
    }
}

// Main function
int main() {
    // Initialize the log
    Log log;
    logInit(&log);

    // Add some log entries
    logAddEntry(&log, "Program started");
    logAddEntry(&log, "First log entry added");

    // Display the log
    logDisplay(&log);

    // Add more log entries
    logAddEntry(&log, "Second log entry added");
    logAddEntry(&log, "Third log entry added");

    // Display the log again
    logDisplay(&log);

    return 0;
}