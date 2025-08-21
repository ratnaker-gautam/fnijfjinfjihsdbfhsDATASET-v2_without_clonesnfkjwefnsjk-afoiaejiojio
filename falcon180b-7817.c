//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum length of a log entry
#define MAX_LOG_ENTRY_LEN 1024

// Define the maximum number of log entries to store
#define MAX_LOG_ENTRIES 100

// Struct to store log entries
typedef struct {
    char message[MAX_LOG_ENTRY_LEN];
    time_t timestamp;
} LogEntry;

// Global variables
LogEntry logEntries[MAX_LOG_ENTRIES];
int numLogEntries = 0;

// Function prototypes
void addLogEntry(char *message);
void printLog();

int main() {
    // Initialize the log
    addLogEntry("Log initialized");

    // Simulate some events and log them
    addLogEntry("King crowned");
    addLogEntry("Dragon sighted");
    addLogEntry("Knight dispatched");

    // Print the log
    printLog();

    return 0;
}

// Add a log entry
void addLogEntry(char *message) {
    if (numLogEntries >= MAX_LOG_ENTRIES) {
        printf("Log full, cannot add entry\n");
        return;
    }

    strncpy(logEntries[numLogEntries].message, message, MAX_LOG_ENTRY_LEN);
    time(&logEntries[numLogEntries].timestamp);
    numLogEntries++;
}

// Print the log
void printLog() {
    printf("Log:\n");
    for (int i = 0; i < numLogEntries; i++) {
        printf("%s - %s\n", ctime(&logEntries[i].timestamp), logEntries[i].message);
    }
}