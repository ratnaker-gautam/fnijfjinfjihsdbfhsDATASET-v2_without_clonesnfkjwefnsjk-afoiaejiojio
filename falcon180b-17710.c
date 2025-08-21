//Falcon-180B DATASET v1.0 Category: System event logger ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000 // maximum number of events that can be stored
#define EVENT_SIZE 64 // maximum size of an event message

typedef struct {
    time_t timestamp; // event timestamp
    char message[EVENT_SIZE]; // event message
} event_t;

event_t events[MAX_EVENTS]; // event buffer
int event_count = 0; // number of events in the buffer

void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer is full. Discarding event.\n");
        return;
    }

    time_t now = time(NULL);
    strncpy(events[event_count].message, message, EVENT_SIZE - 1);
    events[event_count].message[EVENT_SIZE - 1] = '\0'; // ensure null termination
    events[event_count].timestamp = now;
    event_count++;

    printf("Event logged: %s\n", message);
}

void print_events() {
    if (event_count == 0) {
        printf("No events in buffer.\n");
        return;
    }

    for (int i = 0; i < event_count; i++) {
        printf("Timestamp: %s  Message: %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char message[EVENT_SIZE];
        sprintf(message, "Event %d", i);
        log_event(message);
    }

    print_events();

    return 0;
}