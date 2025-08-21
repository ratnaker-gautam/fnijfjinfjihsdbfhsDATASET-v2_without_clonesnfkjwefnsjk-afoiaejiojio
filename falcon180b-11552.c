//Falcon-180B DATASET v1.0 Category: System event logger ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENT_SIZE 1000 // Maximum size of each event
#define MAX_EVENTS 1000 // Maximum number of events that can be stored

// Event data structure
typedef struct {
    char event_type[10]; // Type of event (e.g. "Info", "Error")
    char event_message[MAX_EVENT_SIZE]; // Message associated with the event
} Event;

// Function to add an event to the event log
void add_event(Event* event_log, int num_events, char* event_type, char* event_message) {
    // Check if the event log is full
    if (num_events >= MAX_EVENTS) {
        printf("Event log is full. Cannot add new event.\n");
        return;
    }

    // Find the next empty slot in the event log
    int i;
    for (i = 0; i < num_events; i++) {
        if (event_log[i].event_type[0] == '\0') {
            break;
        }
    }

    // Fill in the event data
    strcpy(event_log[i].event_type, event_type);
    strcpy(event_log[i].event_message, event_message);

    // Increment the number of events in the log
    num_events++;
}

// Function to display the event log
void display_event_log(Event* event_log, int num_events) {
    printf("Event log:\n");
    printf("--------------------\n");
    for (int i = 0; i < num_events; i++) {
        if (event_log[i].event_type[0]!= '\0') {
            printf("Event %d: %s - %s\n", i+1, event_log[i].event_type, event_log[i].event_message);
        }
    }
    printf("--------------------\n");
}

int main() {
    // Initialize the event log
    Event event_log[MAX_EVENTS];
    int num_events = 0;

    // Add some events to the log
    add_event(event_log, num_events, "Info", "Program started.");
    add_event(event_log, num_events, "Info", "Initializing variables.");

    // Display the event log
    display_event_log(event_log, num_events);

    // Add more events to the log
    add_event(event_log, num_events, "Error", "Failed to open file.");
    add_event(event_log, num_events, "Info", "File successfully opened.");

    // Display the updated event log
    display_event_log(event_log, num_events);

    return 0;
}