//Falcon-180B DATASET v1.0 Category: System event logger ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 1024

// Struct to hold event data
typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

// Function to log an event
void log_event(Event* event_log, int num_events, const char* message) {
    time_t now = time(NULL);
    strftime(event_log[num_events].message, MAX_EVENT_LENGTH, "%Y-%m-%d %H:%M:%S", localtime(&now));
    strcat(event_log[num_events].message, " ");
    strcat(event_log[num_events].message, message);
}

// Function to print all logged events
void print_events(Event* event_log, int num_events) {
    for (int i = 0; i < num_events; i++) {
        printf("%s\n", event_log[i].message);
    }
}

int main() {
    // Initialize event log with empty events
    Event event_log[MAX_EVENTS];
    int num_events = 0;

    // Log some example events
    log_event(event_log, num_events, "Program started");
    log_event(event_log, num_events, "Initialized data structures");

    // Simulate some program activity
    for (int i = 0; i < 100; i++) {
        log_event(event_log, num_events, "Performed operation #");
        log_event(event_log, num_events, "Operation completed successfully");
    }

    // Print all logged events
    printf("Event log:\n");
    print_events(event_log, num_events);

    return 0;
}