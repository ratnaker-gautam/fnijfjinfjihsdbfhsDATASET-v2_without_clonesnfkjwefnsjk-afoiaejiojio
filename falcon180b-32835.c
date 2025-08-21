//Falcon-180B DATASET v1.0 Category: System event logger ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 64

// Struct to hold event data
typedef struct {
    char event[EVENT_SIZE];
    time_t timestamp;
} Event;

// Function to log an event
void log_event(Event *event) {
    // Get current time
    time_t now = time(NULL);

    // Format timestamp as string
    char timestamp[32];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));

    // Format event string
    snprintf(event->event, EVENT_SIZE, "%s - %s", timestamp, event->event);
}

// Function to print all events
void print_events(Event *events, int count) {
    for (int i = 0; i < count; i++) {
        printf("%s\n", events[i].event);
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create array to hold events
    Event events[MAX_EVENTS];

    // Loop until 10 events have been logged
    int count = 0;
    while (count < MAX_EVENTS) {
        // Generate random event type
        char *event_type = "Event Type A";
        if (rand() % 2 == 0) {
            event_type = "Event Type B";
        }

        // Generate random event data
        char event_data[EVENT_SIZE - strlen(event_type) - 2];
        for (int i = 0; i < strlen(event_data); i++) {
            event_data[i] = 'a' + rand() % 26;
        }
        snprintf(events[count].event, EVENT_SIZE, "%s: %s", event_type, event_data);

        // Log the event
        log_event(&events[count]);

        // Increment event count
        count++;
    }

    // Print all events
    print_events(events, count);

    return 0;
}