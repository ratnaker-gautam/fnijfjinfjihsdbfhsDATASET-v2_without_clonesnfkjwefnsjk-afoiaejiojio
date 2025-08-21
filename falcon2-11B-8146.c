//Falcon2-11B DATASET v1.0 Category: System event logger ; Style: Cyberpunk
// Cyberpunk Style C Event Logger
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

typedef struct event {
    char event_type[MAX_EVENT_LENGTH];
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

typedef struct event_log {
    Event events[MAX_EVENTS];
    int num_events;
} EventLog;

void event_log_init(EventLog* log) {
    log->num_events = 0;
}

void event_log_add(EventLog* log, char* event_type, char* message, time_t timestamp) {
    Event new_event = {.event_type = event_type,.message = message,.timestamp = timestamp };
    if (log->num_events >= MAX_EVENTS) {
        printf("Event log is full, cannot add more events.\n");
        return;
    }
    log->events[log->num_events] = new_event;
    log->num_events++;
}

void event_log_print(EventLog* log) {
    if (log->num_events == 0) {
        printf("Event log is empty.\n");
        return;
    }
    printf("Event Log:\n");
    for (int i = 0; i < log->num_events; i++) {
        printf("%d) %s - %s - %s\n", i + 1, log->events[i].event_type, log->events[i].message, ctime(&log->events[i].timestamp));
    }
}

int main() {
    EventLog log;
    event_log_init(&log);

    event_log_add(&log, "New Event", "This is a new event", time(NULL));
    event_log_add(&log, "Critical Error", "An unexpected error occurred", time(NULL));
    event_log_add(&log, "Success", "The operation was successful", time(NULL));

    event_log_print(&log);

    return 0;
}