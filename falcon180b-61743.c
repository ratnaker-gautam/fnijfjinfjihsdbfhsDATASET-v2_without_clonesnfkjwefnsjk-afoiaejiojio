//Falcon-180B DATASET v1.0 Category: System event logger ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 100
#define MAX_EVENTS 1000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int num_events = 0;
Event events[MAX_EVENTS];

void log_event(const char* event) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Event buffer is full.\n");
        return;
    }

    strncpy(events[num_events].event, event, MAX_EVENT_SIZE);
    events[num_events].timestamp = time(NULL);

    num_events++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

int main() {
    // Log some events
    log_event("Program started");
    log_event("Entered main function");

    // Do some work...

    // Log more events
    log_event("Exiting main function");
    log_event("Program ended");

    // Print the event log
    print_events();

    return 0;
}