//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 80

// Struct to hold event data
typedef struct event_s {
    char type[EVENT_SIZE];
    char message[EVENT_SIZE];
} event_t;

// Function prototypes
void add_event(event_t *events, int num_events, const char *type, const char *message);
void print_events(event_t *events, int num_events);

int main() {
    event_t events[MAX_EVENTS];
    int num_events = 0;

    // Initialize the event buffer
    memset(events, 0, sizeof(events));

    // Loop indefinitely
    while (1) {
        // Wait for an event
        event_t new_event;
        int event_size = read(0, &new_event, sizeof(new_event));
        if (event_size <= 0) {
            printf("Error: Failed to read event.\n");
            exit(EXIT_FAILURE);
        }

        // Add the event to the buffer
        add_event(events, MAX_EVENTS, new_event.type, new_event.message);
        num_events++;

        // If the buffer is full, remove the oldest event
        if (num_events >= MAX_EVENTS) {
            memmove(events, events + 1, sizeof(event_t) * (MAX_EVENTS - 1));
            num_events--;
        }
    }

    return 0;
}

// Add an event to the buffer
void add_event(event_t *events, int num_events, const char *type, const char *message) {
    if (num_events >= MAX_EVENTS) {
        printf("Warning: Event buffer is full. Dropping oldest event.\n");
        return;
    }

    strncpy(events[num_events].type, type, EVENT_SIZE - 1);
    strncpy(events[num_events].message, message, EVENT_SIZE - 1);
    events[num_events].type[EVENT_SIZE - 1] = '\0';
    events[num_events].message[EVENT_SIZE - 1] = '\0';

    num_events++;
}

// Print all events in the buffer
void print_events(event_t *events, int num_events) {
    printf("Events:\n");
    for (int i = 0; i < num_events; i++) {
        printf("Type: %s\nMessage: %s\n", events[i].type, events[i].message);
    }
}