//Falcon-180B DATASET v1.0 Category: System event logger ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LENGTH 100
#define MAX_NUM_EVENTS 1000

typedef struct {
    char event_type[MAX_EVENT_LENGTH];
    char event_description[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

typedef struct {
    int num_events;
    Event events[MAX_NUM_EVENTS];
} EventLog;

EventLog* create_event_log() {
    EventLog* log = (EventLog*) malloc(sizeof(EventLog));
    if (log == NULL) {
        printf("Failed to create event log.\n");
        exit(1);
    }
    log->num_events = 0;
    return log;
}

void add_event(EventLog* log, char* event_type, char* event_description) {
    if (log->num_events >= MAX_NUM_EVENTS) {
        printf("Event log is full. Cannot add more events.\n");
        return;
    }
    strncpy(log->events[log->num_events].event_type, event_type, MAX_EVENT_LENGTH);
    strncpy(log->events[log->num_events].event_description, event_description, MAX_EVENT_LENGTH);
    log->events[log->num_events].timestamp = time(NULL);
    log->num_events++;
}

void print_event_log(EventLog* log) {
    printf("Event Log:\n");
    for (int i = 0; i < log->num_events; i++) {
        printf("Timestamp: %s\n", ctime(&log->events[i].timestamp));
        printf("Event Type: %s\n", log->events[i].event_type);
        printf("Event Description: %s\n\n", log->events[i].event_description);
    }
}

int main() {
    EventLog* log = create_event_log();
    add_event(log, "INFO", "Program started.");
    add_event(log, "ERROR", "Failed to open file.");
    add_event(log, "WARNING", "Low disk space.");
    print_event_log(log);
    free(log);
    return 0;
}