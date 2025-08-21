//Falcon-180B DATASET v1.0 Category: System event logger ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

// Event structure
typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

// Function to log an event
void log_event(Event *event, const char *event_str) {
    strncpy(event->event, event_str, MAX_EVENT_LENGTH);
    event->timestamp = time(NULL);
}

// Function to print all events
void print_events(Event *events, int num_events) {
    printf("=== Event Log ===\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].event);
    }
}

// Main function
int main() {
    Event events[MAX_EVENTS]; // Event buffer
    int num_events = 0; // Number of events

    // Log some events
    log_event(&events[num_events], "Program started");
    num_events++;

    for (int i = 0; i < 10; i++) {
        log_event(&events[num_events], "Iteration #");
        sprintf(events[num_events].event + strlen(events[num_events].event), "%d", i);
        num_events++;
    }

    log_event(&events[num_events], "Program ended");
    num_events++;

    // Print all events
    print_events(events, num_events);

    return 0;
}