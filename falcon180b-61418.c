//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of events that can be stored in the timeline
#define MAX_EVENTS 1000

// Define the structure of an event in the timeline
typedef struct {
    time_t timestamp;
    char description[100];
} Event;

// Define the timeline data structure
typedef struct {
    int num_events;
    Event events[MAX_EVENTS];
} Timeline;

// Function to add an event to the timeline
void add_event(Timeline *timeline, time_t timestamp, char *description) {
    if (timeline->num_events >= MAX_EVENTS) {
        printf("Error: Timeline is full.\n");
        return;
    }

    timeline->events[timeline->num_events] = (Event) {
       .timestamp = timestamp,
       .description = description
    };

    timeline->num_events++;
}

// Function to print the timeline
void print_timeline(Timeline *timeline) {
    printf("Timeline:\n");
    for (int i = 0; i < timeline->num_events; i++) {
        printf("%s - %s\n", ctime(&timeline->events[i].timestamp), timeline->events[i].description);
    }
}

// Function to simulate time travel
void time_travel(Timeline *timeline, time_t target_timestamp) {
    // Find the index of the target event
    int target_index = -1;
    for (int i = 0; i < timeline->num_events; i++) {
        if (timeline->events[i].timestamp == target_timestamp) {
            target_index = i;
            break;
        }
    }

    // If the target event was not found, return
    if (target_index == -1) {
        printf("Error: Target event not found.\n");
        return;
    }

    // Remove all events after the target event
    for (int i = target_index + 1; i < timeline->num_events; i++) {
        timeline->events[i] = timeline->events[i - 1];
    }

    // Decrement the number of events in the timeline
    timeline->num_events--;

    // Print the updated timeline
    print_timeline(timeline);
}

int main() {
    // Initialize the timeline
    Timeline timeline = {0};

    // Add some events to the timeline
    add_event(&timeline, 1583926400, "Invented the time machine");
    add_event(&timeline, 1590012800, "Traveled back to ancient Rome");
    add_event(&timeline, 1593609600, "Witnessed the signing of the Declaration of Independence");

    // Print the initial timeline
    print_timeline(&timeline);

    // Simulate time travel to the signing of the Declaration of Independence
    time_travel(&timeline, 1593609600);

    // Print the updated timeline
    print_timeline(&timeline);

    return 0;
}