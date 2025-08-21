//Falcon-180B DATASET v1.0 Category: System event logger ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_EVENT_LENGTH 256
#define MAX_COMPUTER_NAME_LENGTH 256

typedef struct {
    char event[MAX_EVENT_LENGTH];
    char computerName[MAX_COMPUTER_NAME_LENGTH];
    time_t timestamp;
} EventLogEntry;

void logEvent(const char* event) {
    EventLogEntry entry;
    strcpy(entry.event, event);
    strcpy(entry.computerName, "MyComputer");
    entry.timestamp = time(NULL);

    // Open the log file in append mode
    FILE* logFile = fopen("eventLog.txt", "a");
    if (logFile == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    // Write the event to the log file
    fprintf(logFile, "%s - %s\n", entry.event, ctime(&entry.timestamp));

    // Close the log file
    fclose(logFile);
}

int main() {
    // Call the logEvent function recursively
    for (int i = 0; i < 5; i++) {
        logEvent("Recursive event");
    }

    // Call the logEvent function iteratively
    for (int i = 0; i < 5; i++) {
        char event[MAX_EVENT_LENGTH];
        sprintf(event, "Iterative event %d", i);
        logEvent(event);
    }

    return 0;
}