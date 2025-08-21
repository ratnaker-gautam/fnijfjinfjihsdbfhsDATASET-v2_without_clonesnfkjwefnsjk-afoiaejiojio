//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of events
#define MAX_EVENTS 100

// Define the structure for an event
typedef struct {
    time_t timestamp;
    char *description;
} Event;

// Define the global event list
Event events[MAX_EVENTS];
int num_events = 0;

// Function to add an event to the list
void add_event(time_t timestamp, char *description) {
    if (num_events == MAX_EVENTS) {
        printf("Error: event list is full.\n");
        return;
    }
    events[num_events++] = (Event) {.timestamp = timestamp,.description = description };
}

// Function to print the event list
void print_events() {
    printf("Event list:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].description);
    }
}

// Function to simulate time travel
void time_travel(time_t target_time) {
    printf("Entering time machine...\n");
    sleep(1);
    printf("Traveling through time...\n");
    sleep(2);
    printf("Arriving at %s...\n", ctime(&target_time));
    sleep(1);
}

int main() {
    // Add some sample events
    add_event(1610612736, "Founding of Rome");
    add_event(1092014400, "Norman Conquest of England");
    add_event(946684800, "Invention of the printing press");

    // Print the initial event list
    print_events();

    // Simulate time travel to the founding of Rome
    time_travel(1610612736);

    // Print the event list again to see the changes
    print_events();

    return 0;
}