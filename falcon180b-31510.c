//Falcon-180B DATASET v1.0 Category: System event logger ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define EVENT_LOG_FILE "events.log"
#define EVENT_LOG_MAX_SIZE (1024 * 1024 * 10) // 10 MB

typedef struct {
    time_t timestamp;
    char event[256];
} EventLogEntry;

static FILE *eventLogFile = NULL;
static size_t eventLogSize = 0;
static EventLogEntry eventLogEntries[EVENT_LOG_MAX_SIZE];

static void initEventLog() {
    eventLogFile = fopen(EVENT_LOG_FILE, "a+");
    if (eventLogFile == NULL) {
        printf("Failed to open event log file: %s\n", EVENT_LOG_FILE);
        exit(EXIT_FAILURE);
    }
    eventLogSize = 0;
}

static void closeEventLog() {
    if (eventLogFile!= NULL) {
        fclose(eventLogFile);
        eventLogFile = NULL;
    }
}

static void logEvent(const char *event) {
    if (eventLogFile == NULL) {
        return;
    }

    if (eventLogSize >= EVENT_LOG_MAX_SIZE) {
        fprintf(stderr, "Event log is full, cannot log event: %s\n", event);
        return;
    }

    EventLogEntry entry = { time(NULL), strdup(event) };
    fwrite(&entry, sizeof(entry), 1, eventLogFile);
    eventLogSize += sizeof(entry);
}

int main() {
    initEventLog();

    for (int i = 0; i < 1000000; i++) {
        char event[64];
        snprintf(event, sizeof(event), "Event %d", i);
        logEvent(event);
    }

    closeEventLog();

    return 0;
}