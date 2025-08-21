//Falcon-180B DATASET v1.0 Category: System event logger ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define EVENT_LOG_FILE "event_log.txt"
#define EVENT_LOG_MAX_SIZE 1000
#define EVENT_LOG_ENTRY_SIZE 64

typedef struct {
    char event[EVENT_LOG_ENTRY_SIZE];
    time_t timestamp;
} EventLogEntry;

FILE *eventLogFile;
EventLogEntry eventLog[EVENT_LOG_MAX_SIZE];
int eventLogIndex = 0;

void initializeEventLog() {
    eventLogFile = fopen(EVENT_LOG_FILE, "w");
    if (eventLogFile == NULL) {
        printf("Error: could not open event log file.\n");
        exit(1);
    }
    fprintf(eventLogFile, "Event\tTimestamp\n");
}

void logEvent(const char *event) {
    if (eventLogIndex >= EVENT_LOG_MAX_SIZE) {
        printf("Error: event log is full.\n");
        return;
    }
    strncpy(eventLog[eventLogIndex].event, event, EVENT_LOG_ENTRY_SIZE - 1);
    eventLog[eventLogIndex].event[EVENT_LOG_ENTRY_SIZE - 1] = '\0';
    time_t now = time(NULL);
    eventLog[eventLogIndex].timestamp = now;
    fprintf(eventLogFile, "%s\t%ld\n", eventLog[eventLogIndex].event, (long)now);
    eventLogIndex++;
}

void printEventLog() {
    rewind(eventLogFile);
    while (fscanf(eventLogFile, "%s\t%ld", eventLog[eventLogIndex].event, &eventLog[eventLogIndex].timestamp) == 2) {
        printf("%s\t%s\n", eventLog[eventLogIndex].event, ctime(&eventLog[eventLogIndex].timestamp));
        eventLogIndex++;
    }
}

int main() {
    initializeEventLog();

    logEvent("Program started.");
    sleep(1);

    logEvent("First event logged.");
    sleep(2);

    logEvent("Second event logged.");
    sleep(3);

    printEventLog();

    fclose(eventLogFile);
    return 0;
}