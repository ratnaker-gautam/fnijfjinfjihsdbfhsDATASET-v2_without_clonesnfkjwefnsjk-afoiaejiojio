//Falcon-180B DATASET v1.0 Category: System event logger ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_SIZE 256

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event log is full. Cannot log event.\n");
        return;
    }

    time_t now = time(NULL);
    strncpy(events[event_count].message, message, MAX_EVENT_SIZE);
    events[event_count].timestamp = now;

    event_count++;
}

void print_events() {
    if (event_count == 0) {
        printf("No events to print.\n");
        return;
    }

    printf("Event log:\n");
    printf("--------------------\n");

    for (int i = 0; i < event_count; i++) {
        printf("%s - %ld\n", events[i].message, events[i].timestamp);
    }
}

int main() {
    log_event("Program started");

    // Example code to generate events
    log_event("Variable x initialized to 5");
    int x = 5;

    log_event("Variable y initialized to 10");
    int y = 10;

    log_event("Variable z initialized to x + y");
    int z = x + y;

    print_events();

    return 0;
}