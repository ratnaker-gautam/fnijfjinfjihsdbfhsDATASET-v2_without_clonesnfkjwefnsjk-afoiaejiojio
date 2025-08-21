//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LENGTH 1024
#define MAX_NUM_EVENTS 100

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

Event events[MAX_NUM_EVENTS];
int num_events = 0;

void log_event(const char* event) {
    if (num_events >= MAX_NUM_EVENTS) {
        printf("Error: Event buffer overflow\n");
        return;
    }

    strncpy(events[num_events].event, event, MAX_EVENT_LENGTH);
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
    // Initialize the event logger
    log_event("Event logger initialized");

    // Simulate some events
    log_event("Sherlock Holmes started investigating a case");
    log_event("Dr. Watson joined the investigation");
    log_event("A clue was found at the crime scene");
    log_event("Suspect identified");
    log_event("Case solved");

    // Print the event log
    print_events();

    return 0;
}