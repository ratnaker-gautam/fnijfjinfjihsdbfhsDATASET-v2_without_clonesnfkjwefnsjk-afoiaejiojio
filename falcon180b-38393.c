//Falcon-180B DATASET v1.0 Category: System event logger ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_LENGTH 1000
#define MAX_EVENTS 1000

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char* event) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event log full\n");
        return;
    }

    strncpy(events[event_count].event, event, MAX_EVENT_LENGTH - 1);
    events[event_count].event[MAX_EVENT_LENGTH - 1] = '\0';

    time_t now = time(NULL);
    events[event_count].timestamp = now;

    ++event_count;
}

void print_events() {
    if (event_count == 0) {
        fprintf(stdout, "No events to display\n");
        return;
    }

    fprintf(stdout, "Timestamp\tEvent\n");
    for (int i = 0; i < event_count; ++i) {
        fprintf(stdout, "%ld\t%s\n", events[i].timestamp, events[i].event);
    }
}

int main() {
    log_event("Program started");

    // Example events
    log_event("User logged in");
    log_event("File uploaded");
    log_event("Database query executed");

    print_events();

    return 0;
}