//Falcon-180B DATASET v1.0 Category: System event logger ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 100
#define MAX_EVENTS 1000

// Event structure
typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Function prototypes
int add_event(Event events[], int num_events, char* event);
void log_event(Event event);
void print_events(Event events[], int num_events);

int main() {
    Event events[MAX_EVENTS];
    int num_events = 0;

    // Initialize the event log
    printf("Initializing event log...\n");
    for (int i = 0; i < MAX_EVENTS; i++) {
        strcpy(events[i].event, "");
        events[i].timestamp = 0;
    }

    // Add some events
    add_event(events, num_events, "Program started");
    add_event(events, num_events, "Initialization complete");

    // Simulate some program activity
    for (int i = 0; i < 10; i++) {
        printf("Doing something...\n");
        sleep(1);
    }

    // Add more events
    add_event(events, num_events, "Activity complete");
    add_event(events, num_events, "Program ended");

    // Print the event log
    printf("\nEvent log:\n");
    print_events(events, num_events);

    return 0;
}

int add_event(Event events[], int num_events, char* event) {
    time_t now = time(NULL);
    strcpy(events[num_events].event, event);
    events[num_events].timestamp = now;
    num_events++;
    return num_events;
}

void log_event(Event event) {
    printf("%s (%ld)\n", event.event, event.timestamp);
}

void print_events(Event events[], int num_events) {
    for (int i = 0; i < num_events; i++) {
        log_event(events[i]);
    }
}