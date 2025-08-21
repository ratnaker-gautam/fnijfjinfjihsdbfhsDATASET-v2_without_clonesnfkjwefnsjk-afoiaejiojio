//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void add_event(Event events[], int event_count, char* event) {
    if (event_count >= MAX_EVENTS) {
        printf("Event log is full, cannot add more events.\n");
        return;
    }

    strncpy(events[event_count].event, event, MAX_EVENT_SIZE);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void print_events(Event events[], int event_count) {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

int main() {
    Event events[MAX_EVENTS];
    int event_count = 0;

    add_event(events, event_count, "Program started");

    // Simulate some events happening
    add_event(events, event_count, "User logged in");
    add_event(events, event_count, "File opened");
    add_event(events, event_count, "Data written to file");

    // Wait for 5 seconds to simulate program running
    sleep(5);

    add_event(events, event_count, "Program exited");

    // Print the event log
    print_events(events, event_count);

    return 0;
}