//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_NAME_LEN 100

// Event structure
typedef struct {
    char name[MAX_EVENT_NAME_LEN];
    time_t timestamp;
    int index;
} event_t;

// Function to compare event timestamps
int compare_events(const void *a, const void *b) {
    const event_t *event_a = (const event_t *)a;
    const event_t *event_b = (const event_t *)b;

    if (event_a->timestamp < event_b->timestamp) {
        return -1;
    } else if (event_a->timestamp == event_b->timestamp) {
        return 0;
    } else {
        return 1;
    }
}

// Function to print event list
void print_event_list(event_t events[], int num_events) {
    printf("Event List:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s: %s\n", events[i].name, ctime(&events[i].timestamp));
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Initialize event list
    event_t events[MAX_EVENTS];
    int num_events = 0;

    // Add some sample events
    events[num_events++] = (event_t){.name = "Invention of Time Machine",.timestamp = 946684800};
    events[num_events++] = (event_t){.name = "First successful time travel",.timestamp = 946692000};
    events[num_events++] = (event_t){.name = "Discovery of parallel universes",.timestamp = 946699200};

    // Shuffle the event list
    qsort(events, num_events, sizeof(event_t), compare_events);

    // Print the shuffled event list
    print_event_list(events, num_events);

    return 0;
}