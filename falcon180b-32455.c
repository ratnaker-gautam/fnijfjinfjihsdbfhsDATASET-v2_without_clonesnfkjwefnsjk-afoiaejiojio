//Falcon-180B DATASET v1.0 Category: System event logger ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LOG_ENTRY_SIZE 512

typedef struct {
    char *timestamp;
    char *message;
} LogEntry;

int main() {
    FILE *logFile;
    LogEntry logEntries[MAX_LOG_ENTRIES];
    int numEntries = 0;

    // Open log file for writing
    logFile = fopen("event_log.txt", "w");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    // Initialize log entries
    memset(logEntries, 0, sizeof(LogEntry) * MAX_LOG_ENTRIES);

    // Log startup event
    time_t now = time(NULL);
    char *timestamp = ctime(&now);
    strncpy(logEntries[numEntries].timestamp, timestamp, MAX_LOG_ENTRY_SIZE - 1);
    strcpy(logEntries[numEntries].message, "Program started.");
    numEntries++;

    // Simulate program events
    for (int i = 0; i < 10; i++) {
        time_t eventTime = time(NULL);
        char *eventTimestamp = ctime(&eventTime);
        sprintf(logEntries[numEntries].timestamp, "%s - Event #%d\n", eventTimestamp, i + 1);
        sprintf(logEntries[numEntries].message, "Event #%d occurred.", i + 1);
        numEntries++;

        // Write log entries to file if buffer is full
        if (numEntries == MAX_LOG_ENTRIES) {
            for (int j = 0; j < numEntries; j++) {
                fprintf(logFile, "%s\n", logEntries[j].message);
            }
            numEntries = 0;
        }
    }

    // Log shutdown event
    time_t shutdownTime = time(NULL);
    char *shutdownTimestamp = ctime(&shutdownTime);
    strncpy(logEntries[numEntries].timestamp, shutdownTimestamp, MAX_LOG_ENTRY_SIZE - 1);
    strcpy(logEntries[numEntries].message, "Program shutdown.");
    numEntries++;

    // Write remaining log entries to file
    if (numEntries > 0) {
        for (int j = 0; j < numEntries; j++) {
            fprintf(logFile, "%s\n", logEntries[j].message);
        }
    }

    // Close log file
    fclose(logFile);

    return 0;
}