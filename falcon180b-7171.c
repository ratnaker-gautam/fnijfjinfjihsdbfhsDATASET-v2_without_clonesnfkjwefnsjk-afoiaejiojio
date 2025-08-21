//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100

// Event structure
typedef struct {
    time_t timestamp;
    char *description;
} Event;

// Function to compare event timestamps (for sorting)
int compare_events(const void *a, const void *b) {
    const Event *eventA = (const Event *)a;
    const Event *eventB = (const Event *)b;

    if (eventA->timestamp < eventB->timestamp) {
        return -1;
    } else if (eventA->timestamp == eventB->timestamp) {
        return 0;
    } else {
        return 1;
    }
}

// Function to print the event list
void print_events(Event events[], int num_events) {
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].description);
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize event list
    Event events[MAX_EVENTS];
    int num_events = 0;

    // Add some example events
    events[num_events++] = (Event){.timestamp = 1609459200,.description = "Invention of the time machine"};
    events[num_events++] = (Event){.timestamp = 244058400,.description = "First successful time travel experiment"};
    events[num_events++] = (Event){.timestamp = 578363200,.description = "Discovery of parallel universes"};

    // Shuffle the event list
    for (int i = 0; i < num_events; i++) {
        int j = rand() % num_events;
        Event temp = events[i];
        events[i] = events[j];
        events[j] = temp;
    }

    // Sort the event list by timestamp
    qsort(events, num_events, sizeof(Event), compare_events);

    // Print the sorted event list
    printf("Timeline of significant events in time travel history:\n");
    print_events(events, num_events);

    return 0;
}