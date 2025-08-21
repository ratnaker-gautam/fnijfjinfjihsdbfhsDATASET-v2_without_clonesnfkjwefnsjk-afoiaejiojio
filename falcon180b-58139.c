//Falcon-180B DATASET v1.0 Category: System event logger ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the maximum number of events that can be logged
#define MAX_EVENTS 100

// Define the structure for each event
typedef struct {
    char event_type[20];
    char event_description[100];
    time_t event_timestamp;
} Event;

// Declare the global event log array
Event event_log[MAX_EVENTS];

// Declare the current event index
int current_event_index = 0;

// Function to log a new event
void log_event(char* event_type, char* event_description) {
    // Check if the event log is full
    if (current_event_index >= MAX_EVENTS) {
        printf("Event log is full!\n");
        return;
    }

    // Get the current timestamp
    time_t current_timestamp = time(NULL);

    // Set the event data for the new event
    strcpy(event_log[current_event_index].event_type, event_type);
    strcpy(event_log[current_event_index].event_description, event_description);
    event_log[current_event_index].event_timestamp = current_timestamp;

    // Increment the current event index
    current_event_index++;
}

// Function to display the event log
void display_event_log() {
    printf("Event log:\n");
    for (int i = 0; i < current_event_index; i++) {
        printf("Event type: %s\n", event_log[i].event_type);
        printf("Event description: %s\n", event_log[i].event_description);
        printf("Event timestamp: %s\n\n", ctime(&event_log[i].event_timestamp));
    }
}

// Main function
int main() {
    // Log some sample events
    log_event("Info", "Program started");
    log_event("Warning", "Memory usage exceeds 50%");
    log_event("Error", "File not found");

    // Display the event log
    display_event_log();

    return 0;
}