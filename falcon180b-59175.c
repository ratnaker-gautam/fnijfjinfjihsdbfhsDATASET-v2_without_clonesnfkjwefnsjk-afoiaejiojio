//Falcon-180B DATASET v1.0 Category: System event logger ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define EVENT_LOG_FILE "event.log"
#define EVENT_LOG_MAX_SIZE (1024 * 1024) // 1MB
#define EVENT_LOG_ENTRY_MAX_SIZE 1024

typedef struct {
    time_t timestamp;
    char message[EVENT_LOG_ENTRY_MAX_SIZE];
} EventLogEntry;

FILE *eventLogFile;
EventLogEntry eventLog[EVENT_LOG_MAX_SIZE];
int eventLogIndex;

void initEventLog() {
    eventLogFile = fopen(EVENT_LOG_FILE, "w");
    if (eventLogFile == NULL) {
        printf("Error: Failed to open event log file.\n");
        exit(1);
    }
    eventLogIndex = 0;
}

void logEvent(const char *message) {
    if (eventLogIndex >= EVENT_LOG_MAX_SIZE) {
        printf("Error: Event log is full.\n");
        return;
    }

    strncpy(eventLog[eventLogIndex].message, message, EVENT_LOG_ENTRY_MAX_SIZE - 1);
    eventLog[eventLogIndex].message[EVENT_LOG_ENTRY_MAX_SIZE - 1] = '\0';
    eventLog[eventLogIndex].timestamp = time(NULL);
    eventLogIndex++;

    fseek(eventLogFile, 0, SEEK_END);
    fprintf(eventLogFile, "%s\n", eventLog[eventLogIndex - 1].message);
    fflush(eventLogFile);
}

void closeEventLog() {
    fclose(eventLogFile);
}

int main() {
    initEventLog();

    logEvent("Program started.");

    sleep(5);

    logEvent("Program paused.");

    sleep(5);

    logEvent("Program resumed.");

    closeEventLog();

    return 0;
}