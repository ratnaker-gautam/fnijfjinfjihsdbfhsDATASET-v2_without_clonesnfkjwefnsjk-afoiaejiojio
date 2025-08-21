//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of years to simulate
#define MAX_YEARS 100

// Define the maximum number of events that can occur in a year
#define MAX_EVENTS 10

// Define the structure of an event
typedef struct event {
    int year;
    char *description;
} event;

// Define the function to generate a random event
event generate_event(int year) {
    // Create an array of possible events
    char *events[] = {
        "You win the lottery!",
        "You get a new job.",
        "You meet the love of your life.",
        "You get into a car accident.",
        "You get sick.",
        "You die."
    };

    // Get a random event
    int random_event = rand() % 6;

    // Create the event
    event e;
    e.year = year;
    e.description = events[random_event];

    // Return the event
    return e;
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of events
    event events[MAX_YEARS * MAX_EVENTS];

    // Generate events for each year
    for (int i = 0; i < MAX_YEARS; i++) {
        // Get a random number of events for the year
        int num_events = rand() % MAX_EVENTS;

        // Generate events for the year
        for (int j = 0; j < num_events; j++) {
            // Get a random event
            event e = generate_event(i);

            // Add the event to the array
            events[i * MAX_EVENTS + j] = e;
        }
    }

    // Print the events
    for (int i = 0; i < MAX_YEARS * MAX_EVENTS; i++) {
        // Get the event
        event e = events[i];

        // Print the event
        printf("%d: %s\n", e.year, e.description);
    }

    return 0;
}