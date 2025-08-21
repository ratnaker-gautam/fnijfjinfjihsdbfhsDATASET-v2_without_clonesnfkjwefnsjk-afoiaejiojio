//Falcon-180B DATASET v1.0 Category: System event logger ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define EVENT_LOG_FILE "event_log.txt"
#define MAX_LOG_SIZE 1000000 // 1 MB
#define MAX_EVENT_SIZE 1024 // 1 KB

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} EventLogEntry;

FILE *eventLogFile;
int eventLogSize = 0;

void initEventLog() {
    eventLogFile = fopen(EVENT_LOG_FILE, "a");
    if (eventLogFile == NULL) {
        fprintf(stderr, "Error: Failed to open event log file for writing.\n");
        exit(1);
    }
}

void logEvent(const char *event) {
    if (eventLogSize >= MAX_LOG_SIZE) {
        fprintf(stderr, "Warning: Event log size limit reached. Truncating log.\n");
        ftruncate(fileno(eventLogFile), 0);
        eventLogSize = 0;
    }

    EventLogEntry entry;
    strncpy(entry.event, event, MAX_EVENT_SIZE - 1); // Ensure null termination
    entry.event[MAX_EVENT_SIZE - 1] = '\0';
    entry.timestamp = time(NULL);

    fwrite(&entry, sizeof(EventLogEntry), 1, eventLogFile);
    eventLogSize += sizeof(EventLogEntry);
}

void closeEventLog() {
    fclose(eventLogFile);
}

int main() {
    initEventLog();

    logEvent("Program started");

    // Example events
    logEvent("Button clicked");
    logEvent("File saved");
    logEvent("Network request sent");

    closeEventLog();

    return 0;
}