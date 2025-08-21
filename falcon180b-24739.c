//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct {
    char message[MAX_LOG_ENTRY_LENGTH];
    time_t timestamp;
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int numLogEntries = 0;

void addLogEntry(const char* message) {
    if (numLogEntries >= MAX_LOG_ENTRIES) {
        printf("Error: Log is full.\n");
        return;
    }

    time_t now = time(NULL);
    strcpy(logEntries[numLogEntries].message, message);
    logEntries[numLogEntries].timestamp = now;
    numLogEntries++;
}

void printLog() {
    if (numLogEntries == 0) {
        printf("Log is empty.\n");
        return;
    }

    printf("Log:\n");
    for (int i = 0; i < numLogEntries; i++) {
        printf("Message: %s\n", logEntries[i].message);
        printf("Timestamp: %s\n", ctime(&logEntries[i].timestamp));
        printf("\n");
    }
}

int main() {
    addLogEntry("Program started.");
    addLogEntry("First log entry added.");
    addLogEntry("Second log entry added.");
    addLogEntry("Third log entry added.");
    addLogEntry("Fourth log entry added.");
    addLogEntry("Fifth log entry added.");
    addLogEntry("Sixth log entry added.");
    addLogEntry("Seventh log entry added.");
    addLogEntry("Eighth log entry added.");
    addLogEntry("Ninth log entry added.");
    addLogEntry("Tenth log entry added.");

    printLog();

    return 0;
}