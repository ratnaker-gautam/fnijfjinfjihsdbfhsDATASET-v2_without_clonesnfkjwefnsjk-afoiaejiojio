//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of events that can be stored in the timeline
#define MAX_EVENTS 1000

// Define the structure for each event in the timeline
typedef struct {
    time_t timestamp;
    char description[100];
} Event;

// Initialize the timeline with no events
void init_timeline(Event* timeline) {
    for (int i = 0; i < MAX_EVENTS; i++) {
        timeline[i].timestamp = 0;
        timeline[i].description[0] = '\0';
    }
}

// Add an event to the timeline
void add_event(Event* timeline, char* description) {
    time_t current_time = time(NULL);
    int index = 0;

    // Find the next available slot in the timeline
    while (timeline[index].timestamp!= 0 && index < MAX_EVENTS - 1) {
        index++;
    }

    // Add the event to the timeline
    timeline[index].timestamp = current_time;
    strncpy(timeline[index].description, description, 99);
}

// Print the timeline
void print_timeline(Event* timeline) {
    printf("Timeline:\n");
    for (int i = 0; i < MAX_EVENTS; i++) {
        if (timeline[i].timestamp!= 0) {
            printf("%s - %s\n", ctime(&timeline[i].timestamp), timeline[i].description);
        }
    }
}

// Main function
int main() {
    // Initialize the timeline
    Event timeline[MAX_EVENTS];
    init_timeline(timeline);

    // Add some events to the timeline
    add_event(timeline, "Program started");
    add_event(timeline, "First event added");

    // Print the timeline
    print_timeline(timeline);

    // Simulate time travel by changing an event in the past
    timeline[0].description[0] = '\0';
    add_event(timeline, "Program started (again)");

    // Print the updated timeline
    print_timeline(timeline);

    return 0;
}