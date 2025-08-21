//Falcon-180B DATASET v1.0 Category: System event logger ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of events that can be stored
#define MAX_EVENTS 1000

// Struct to store event information
typedef struct {
    char* message;
    time_t timestamp;
} Event;

// Global variables
int event_count = 0;
Event events[MAX_EVENTS];

// Function to log an event
void log_event(char* message) {
    // Get the current time
    time_t now = time(NULL);

    // Store the event in the next available slot
    events[event_count].message = message;
    events[event_count].timestamp = now;

    // Increment the event count
    event_count++;
}

// Function to print all events
void print_events() {
    printf("Event Log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s\n", events[i].message, ctime(&events[i].timestamp));
    }
}

int main() {
    // Log some events
    log_event("Program started");
    log_event("Initializing variables");
    log_event("Opening file");

    // Do some work...

    // Log more events
    log_event("Reading data from file");
    log_event("Processing data");
    log_event("Writing results to file");

    // Print the event log
    print_events();

    return 0;
}