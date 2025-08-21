//Falcon-180B DATASET v1.0 Category: System event logger ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Event structure
typedef struct {
    char event[100];
    time_t timestamp;
} Event;

// Function declarations
void add_event(Event* event_list, int size, char* event);
void print_events(Event* event_list, int size);
int main() {
    int size = 10;
    Event* event_list = (Event*) malloc(size * sizeof(Event));
    if (event_list == NULL) {
        printf("Error allocating memory for event list.\n");
        return 1;
    }
    memset(event_list, 0, size * sizeof(Event));

    // Add some events
    add_event(event_list, size, "Program started");
    add_event(event_list, size, "Memory allocated successfully");

    // Simulate some program activity
    for (int i = 0; i < 5; i++) {
        printf("Doing some work...\n");
        sleep(1);
    }

    // Add more events
    add_event(event_list, size, "Program finished");

    printf("Event log:\n");
    print_events(event_list, size);

    free(event_list);
    return 0;
}

void add_event(Event* event_list, int size, char* event) {
    time_t now = time(NULL);
    strncpy(event_list[size - 1].event, event, 100);
    event_list[size - 1].timestamp = now;
}

void print_events(Event* event_list, int size) {
    for (int i = 0; i < size; i++) {
        printf("%s - %s\n", event_list[i].event, ctime(&event_list[i].timestamp));
    }
}