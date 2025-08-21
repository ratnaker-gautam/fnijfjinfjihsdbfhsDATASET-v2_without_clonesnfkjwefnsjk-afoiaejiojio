//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100

// Event structure
typedef struct {
    time_t time;
    char *description;
} Event;

// Function prototypes
void add_event(Event *events, int *num_events, time_t time, char *description);
void print_events(Event *events, int num_events);
void time_travel(Event *events, int num_events, time_t target_time);

int main() {
    Event events[MAX_EVENTS];
    int num_events = 0;

    // Add some historical events
    add_event(events, &num_events, 1492, "Columbus discovers America");
    add_event(events, &num_events, 1969, "First moon landing");
    add_event(events, &num_events, 1989, "Fall of the Berlin Wall");

    // Print the initial timeline
    printf("Initial timeline:\n");
    print_events(events, num_events);

    // Time travel to the year 2050
    time_t target_time = 2050;
    time_travel(events, num_events, target_time);

    // Print the updated timeline after time travel
    printf("\nTimeline after time travel to %d:\n", target_time);
    print_events(events, num_events);

    return 0;
}

// Add an event to the list
void add_event(Event *events, int *num_events, time_t time, char *description) {
    if (*num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    events[*num_events].time = time;
    events[*num_events].description = description;
    (*num_events)++;
}

// Print the list of events
void print_events(Event *events, int num_events) {
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].time), events[i].description);
    }
}

// Time travel to a specific year
void time_travel(Event *events, int num_events, time_t target_time) {
    for (int i = 0; i < num_events; i++) {
        if (events[i].time > target_time) {
            // Remove future events
            for (int j = i; j < num_events - 1; j++) {
                events[j] = events[j + 1];
            }
            num_events--;
            i--;
        }
    }
}