//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 80

typedef struct event {
    time_t timestamp;
    char description[EVENT_SIZE];
} event_t;

int event_count = 0;
event_t events[MAX_EVENTS];

void log_event(const char* description) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full\n");
        return;
    }

    event_t* event = &events[event_count];
    time(&event->timestamp);
    strncpy(event->description, description, EVENT_SIZE);
    event_count++;
}

void print_events() {
    if (event_count == 0) {
        printf("No events logged\n");
        return;
    }

    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s (%ld)\n", events[i].description, events[i].timestamp);
    }
}

int main() {
    log_event("System started");

    // Simulate some events
    log_event("User logged in");
    log_event("File opened");
    log_event("Network connection established");

    sleep(5);

    log_event("System stopped");

    print_events();

    return 0;
}