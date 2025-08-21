//Falcon-180B DATASET v1.0 Category: System event logger ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000
#define EVENT_SIZE 100

typedef struct {
    char event[EVENT_SIZE];
    time_t timestamp;
} event_t;

event_t events[MAX_EVENTS];
int event_count = 0;

void log_event(char* event) {
    if (event_count >= MAX_EVENTS) {
        printf("Event log is full! Can't log anymore events.\n");
        return;
    }

    strncpy(events[event_count].event, event, EVENT_SIZE);
    events[event_count].timestamp = time(NULL);
    event_count++;

    printf("Event logged: %s\n", event);
}

void print_events() {
    if (event_count == 0) {
        printf("No events to print.\n");
        return;
    }

    for (int i = 0; i < event_count; i++) {
        printf("[%d] %s - %s\n", i+1, events[i].event, ctime(&events[i].timestamp));
    }
}

int main() {
    log_event("Program started.");

    for (int i = 0; i < 10; i++) {
        char event[EVENT_SIZE];
        sprintf(event, "Event %d", i+1);
        log_event(event);
    }

    print_events();

    return 0;
}