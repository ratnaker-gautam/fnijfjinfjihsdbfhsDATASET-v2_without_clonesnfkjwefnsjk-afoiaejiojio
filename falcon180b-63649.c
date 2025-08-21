//Falcon-180B DATASET v1.0 Category: System event logger ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LOG_FILE "event_log.txt"
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char event[64];
    char details[256];
    time_t timestamp;
} LogEntry;

FILE *logFile;
int logEntries = 0;

void initLog() {
    logFile = fopen(LOG_FILE, "w");
    if (logFile == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }
}

void logEvent(const char *event, const char *details) {
    if (logEntries >= MAX_LOG_ENTRIES) {
        printf("Warning: Log file is full.\n");
        return;
    }

    LogEntry entry;
    strncpy(entry.event, event, 64);
    strncpy(entry.details, details, 256);
    entry.timestamp = time(NULL);

    fprintf(logFile, "Event: %s\nDetails: %s\nTimestamp: %s\n", entry.event, entry.details, ctime(&entry.timestamp));

    logEntries++;
}

void closeLog() {
    fclose(logFile);
}

int main() {
    initLog();

    logEvent("Program started", "");

    for (int i = 0; i < 10; i++) {
        char details[32];
        sprintf(details, "Iteration %d", i);
        logEvent("Iteration", details);
        sleep(1);
    }

    logEvent("Program ended", "");

    closeLog();

    return 0;
}