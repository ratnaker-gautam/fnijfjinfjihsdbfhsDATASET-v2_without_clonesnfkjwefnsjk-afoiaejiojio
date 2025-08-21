//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Defining the maximum number of events that can be stored
#define MAX_EVENTS 100

// Defining the structure for each event
typedef struct {
    time_t timestamp;
    char description[100];
} Event;

// Defining the global event array
Event events[MAX_EVENTS];

// Defining the current number of events
int num_events = 0;

// Function to add a new event
void add_event(char* description) {
    // Check if the maximum number of events has been reached
    if (num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    // Get the current timestamp
    time_t now = time(NULL);

    // Add the new event to the array
    events[num_events++] = (Event) {
       .timestamp = now,
       .description = description
    };

    // Print a confirmation message
    printf("Event added: %s\n", description);
}

// Function to display all events
void display_events() {
    // Check if there are any events to display
    if (num_events == 0) {
        printf("No events found.\n");
        return;
    }

    // Display the events in reverse chronological order
    for (int i = num_events - 1; i >= 0; i--) {
        printf("%s (%ld)\n", events[i].description, events[i].timestamp);
    }
}

// Function to travel back in time and remove the most recent event
void time_travel() {
    // Check if there are any events to remove
    if (num_events == 0) {
        printf("No events found.\n");
        return;
    }

    // Remove the most recent event
    num_events--;

    // Print a confirmation message
    printf("Event removed: %s\n", events[num_events].description);
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Add some sample events
    add_event("Program started");
    add_event("Seed set");

    // Display the events
    display_events();

    // Time travel back and remove the most recent event
    time_travel();

    // Display the events again
    display_events();

    return 0;
}