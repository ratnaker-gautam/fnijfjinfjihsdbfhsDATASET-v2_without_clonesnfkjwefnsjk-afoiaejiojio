//Falcon-180B DATASET v1.0 Category: System event logger ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 256

// Event structure
typedef struct {
    char name[MAX_EVENT_LENGTH];
    int timestamp;
} Event;

// Event log structure
typedef struct {
    Event events[MAX_EVENTS];
    int current_event;
} EventLog;

// Initialize the event log
void event_log_init(EventLog *log) {
    log->current_event = 0;
}

// Add an event to the log
void event_log_add(EventLog *log, const char *name, int timestamp) {
    if (log->current_event >= MAX_EVENTS) {
        printf("Error: Event log is full.\n");
        return;
    }

    strncpy(log->events[log->current_event].name, name, MAX_EVENT_LENGTH);
    log->events[log->current_event].timestamp = timestamp;
    log->current_event++;
}

// Print the event log
void event_log_print(const EventLog *log) {
    printf("Event log:\n");
    for (int i = 0; i < log->current_event; i++) {
        printf("Event %d: %s (timestamp %d)\n", i+1, log->events[i].name, log->events[i].timestamp);
    }
}

// Main program
int main() {
    // Initialize the event log
    EventLog log;
    event_log_init(&log);

    // Add some events
    event_log_add(&log, "Program started", 1626479200);
    event_log_add(&log, "User logged in", 1626480000);
    event_log_add(&log, "File uploaded", 1626480400);

    // Print the event log
    event_log_print(&log);

    return 0;
}