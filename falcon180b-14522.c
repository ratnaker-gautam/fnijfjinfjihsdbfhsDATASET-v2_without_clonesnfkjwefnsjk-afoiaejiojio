//Falcon-180B DATASET v1.0 Category: System event logger ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_LENGTH 512
#define MAX_EVENTS 1000

typedef struct event {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

static Event events[MAX_EVENTS];
static int event_count = 0;

void log_event(const char* message) {
    time_t now = time(NULL);
    strncpy(events[event_count].message, message, MAX_EVENT_LENGTH);
    events[event_count].timestamp = now;
    event_count++;
    if (event_count >= MAX_EVENTS) {
        event_count = 0;
    }
}

void print_events() {
    int i;
    for (i = 0; i < event_count; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

int main() {
    int i;

    // Initialize the event logger
    log_event("Event logger started");

    // Simulate some events
    log_event("Button clicked");
    log_event("File opened");
    log_event("Database query executed");

    // Print the event log
    print_events();

    // Wait for user to press Enter
    printf("Press Enter to exit...\n");
    getchar();

    return 0;
}