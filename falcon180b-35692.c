//Falcon-180B DATASET v1.0 Category: System event logger ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENT_SIZE 100
#define MAX_EVENTS 100

// Event structure
typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Event log structure
typedef struct {
    Event events[MAX_EVENTS];
    int num_events;
} EventLog;

// Initialize event log
void init_event_log(EventLog* log) {
    memset(log, 0, sizeof(EventLog));
}

// Add event to log
void add_event(EventLog* log, char* event) {
    if (log->num_events >= MAX_EVENTS) {
        printf("Event log is full, cannot add more events.\n");
        return;
    }
    strncpy(log->events[log->num_events].event, event, MAX_EVENT_SIZE);
    log->events[log->num_events].timestamp = time(NULL);
    log->num_events++;
}

// Print event log
void print_event_log(EventLog* log) {
    printf("Event log:\n");
    for (int i = 0; i < log->num_events; i++) {
        printf("Event %d: %s\n", i+1, log->events[i].event);
        printf("Timestamp: %s\n", ctime(&log->events[i].timestamp));
        printf("\n");
    }
}

// Main function
int main() {
    EventLog log;
    init_event_log(&log);

    // Example events
    add_event(&log, "Program started");
    add_event(&log, "User logged in");
    add_event(&log, "File opened");
    add_event(&log, "Data processed");

    // Print event log
    print_event_log(&log);

    return 0;
}