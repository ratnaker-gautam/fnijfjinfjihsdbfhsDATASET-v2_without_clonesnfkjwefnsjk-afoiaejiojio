//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 80

// Struct to hold event data
typedef struct {
    time_t timestamp;
    char description[MAX_EVENT_LENGTH];
} Event;

// Function to compare two events based on their timestamps
int compare_events(const void *a, const void *b) {
    const Event *event_a = (const Event *)a;
    const Event *event_b = (const Event *)b;

    if (event_a->timestamp < event_b->timestamp) {
        return -1;
    } else if (event_a->timestamp > event_b->timestamp) {
        return 1;
    } else {
        return 0;
    }
}

// Function to print the list of events in chronological order
void print_events(Event events[], int num_events) {
    qsort(events, num_events, sizeof(Event), compare_events);

    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].description);
    }
}

// Function to add an event to the list
void add_event(Event events[], int *num_events, time_t timestamp, char *description) {
    if (*num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    strncpy(events[*num_events].description, description, MAX_EVENT_LENGTH);
    events[*num_events].timestamp = timestamp;
    (*num_events)++;
}

// Function to remove an event from the list
void remove_event(Event events[], int *num_events, time_t timestamp) {
    for (int i = 0; i < *num_events; i++) {
        if (events[i].timestamp == timestamp) {
            memmove(&events[i], &events[i+1], sizeof(Event) * (*num_events - i - 1));
            (*num_events)--;
            return;
        }
    }
}

// Function to time travel to a specific event
void time_travel(Event events[], int num_events, time_t target_timestamp) {
    for (int i = 0; i < num_events; i++) {
        if (events[i].timestamp == target_timestamp) {
            printf("Time travel successful! You have arrived at %s.\n", ctime(&target_timestamp));
            return;
        }
    }

    printf("Error: Target event not found.\n");
}

int main() {
    Event events[MAX_EVENTS];
    int num_events = 0;

    // Add initial event
    add_event(events, &num_events, time(NULL), "You invent a time machine.");

    // Add more events as desired
    add_event(events, &num_events, time(NULL) + 3600, "You travel back in time one hour.");
    add_event(events, &num_events, time(NULL) + 7200, "You travel forward in time two hours.");

    // Print list of events
    print_events(events, num_events);

    // Time travel to a specific event
    time_t target_timestamp = time(NULL) - 3600;
    time_travel(events, num_events, target_timestamp);

    // Remove an event
    remove_event(events, &num_events, time(NULL) - 7200);

    // Print updated list of events
    print_events(events, num_events);

    return 0;
}