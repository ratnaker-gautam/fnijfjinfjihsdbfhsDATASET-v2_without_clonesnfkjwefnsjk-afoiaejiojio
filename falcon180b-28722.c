//Falcon-180B DATASET v1.0 Category: System event logger ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 256

typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void log_event(const char* message) {
    if (num_events >= MAX_EVENTS) {
        printf("Event buffer full, dropping event.\n");
        return;
    }

    strncpy(events[num_events].message, message, MAX_EVENT_LENGTH);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s (%ld)\n", events[i].message, events[i].timestamp);
    }
}

int main() {
    log_event("Program started");

    // Example events
    log_event("Initialized database connection");
    log_event("Loaded configuration file");
    log_event("Started listening on port 8080");

    sleep(5);

    log_event("Received request from client");
    log_event("Processed request successfully");

    sleep(10);

    log_event("Encountered error while processing request");

    print_events();

    return 0;
}