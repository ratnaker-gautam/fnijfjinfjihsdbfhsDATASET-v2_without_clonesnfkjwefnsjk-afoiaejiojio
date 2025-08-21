//Falcon-180B DATASET v1.0 Category: System event logger ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 256
#define MAX_EVENTS 100

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(const char* event) {
    if (event_count >= MAX_EVENTS) {
        printf("Event log is full. Cannot log event: %s\n", event);
        return;
    }

    strncpy(events[event_count].event, event, MAX_EVENT_SIZE);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void print_event_log() {
    if (event_count == 0) {
        printf("Event log is empty.\n");
        return;
    }

    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %ld\n", events[i].event, events[i].timestamp);
    }
}

int main() {
    log_event("Program started");

    // Simulate some events happening
    log_event("Button clicked");
    log_event("File saved");
    log_event("Network connection established");

    // Wait for user input before exiting
    printf("Press enter to exit...\n");
    getchar();

    return 0;
}