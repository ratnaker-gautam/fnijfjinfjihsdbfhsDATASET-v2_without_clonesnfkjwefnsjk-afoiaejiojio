//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100

// Event structure
typedef struct {
    time_t timestamp;
    char *description;
} Event;

// Function prototypes
void add_event(Event *events, int *num_events, time_t timestamp, char *description);
void print_events(Event *events, int num_events);
void travel_to_time(Event *events, int num_events, time_t target_time);

int main() {
    Event events[MAX_EVENTS];
    int num_events = 0;

    // Add some initial events
    add_event(events, &num_events, 0, "Big Bang");
    add_event(events, &num_events, 2021 - 1900, "First powered flight by the Wright brothers");

    // Print the initial timeline
    printf("Initial timeline:\n");
    print_events(events, num_events);

    // Travel back in time and add an event
    time_t target_time = 1903 - 1900;
    travel_to_time(events, num_events, target_time);
    add_event(events, &num_events, target_time, "First powered flight by the Wright brothers (again)");

    // Print the updated timeline
    printf("\nTimeline after traveling back in time:\n");
    print_events(events, num_events);

    // Travel forward in time and print the timeline
    time_t future_time = 2100 - 1900;
    travel_to_time(events, num_events, future_time);
    printf("\nTimeline after traveling forward in time:\n");
    print_events(events, num_events);

    return 0;
}

void add_event(Event *events, int *num_events, time_t timestamp, char *description) {
    if (*num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    events[*num_events].timestamp = timestamp;
    events[*num_events].description = description;
    (*num_events)++;
}

void print_events(Event *events, int num_events) {
    for (int i = 0; i < num_events; i++) {
        printf("%ld: %s\n", events[i].timestamp, events[i].description);
    }
}

void travel_to_time(Event *events, int num_events, time_t target_time) {
    for (int i = 0; i < num_events; i++) {
        if (events[i].timestamp > target_time) {
            events[i].timestamp -= target_time - events[i].timestamp;
        }
    }
}