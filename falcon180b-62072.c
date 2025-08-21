//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000

// Event structure
struct event {
    time_t time;
    char *message;
};

// Function prototypes
void add_event(struct event *events, int *num_events, time_t time, char *message);
void print_events(struct event events[], int num_events);
void time_travel(struct event events[], int num_events, time_t target_time);

int main() {
    struct event events[MAX_EVENTS];
    int num_events = 0;

    // Add some sample events
    add_event(events, &num_events, 1582019200, "First event");
    add_event(events, &num_events, 1582022800, "Second event");
    add_event(events, &num_events, 1582026400, "Third event");

    print_events(events, num_events);

    // Time travel to the second event
    time_t target_time = 1582022800;
    time_travel(events, num_events, target_time);

    return 0;
}

// Adds an event to the list
void add_event(struct event *events, int *num_events, time_t time, char *message) {
    if (*num_events >= MAX_EVENTS) {
        printf("Error: Event list is full.\n");
        return;
    }

    events[*num_events].time = time;
    events[*num_events].message = message;
    (*num_events)++;
}

// Prints the list of events
void print_events(struct event events[], int num_events) {
    printf("Event list:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%ld: %s\n", events[i].time, events[i].message);
    }
}

// Time travels to the specified event
void time_travel(struct event events[], int num_events, time_t target_time) {
    for (int i = 0; i < num_events; i++) {
        if (events[i].time == target_time) {
            printf("Time travel successful! You are now at event %d.\n", i+1);
            return;
        }
    }

    printf("Error: Target event not found.\n");
}