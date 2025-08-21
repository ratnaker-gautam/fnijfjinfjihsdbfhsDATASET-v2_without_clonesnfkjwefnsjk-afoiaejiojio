//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_NAME_LEN 64

typedef struct {
    char name[MAX_EVENT_NAME_LEN];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void add_event(char* name) {
    if (num_events >= MAX_EVENTS) {
        printf("Too many events!\n");
        exit(1);
    }

    strncpy(events[num_events].name, name, MAX_EVENT_NAME_LEN);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void travel_to_event(int event_index) {
    if (event_index < 0 || event_index >= num_events) {
        printf("Invalid event index!\n");
        exit(1);
    }

    time_t target_timestamp = events[event_index].timestamp;
    struct tm* target_tm = localtime(&target_timestamp);

    printf("Traveling to event '%s' at %s...\n", events[event_index].name, asctime(target_tm));

    // Simulate time travel
    time_t current_timestamp = time(NULL);
    while (difftime(current_timestamp, target_timestamp) > 0) {
        sleep(1);
        current_timestamp = time(NULL);
    }

    printf("Arrived at event '%s' at %s!\n", events[event_index].name, asctime(target_tm));
}

void list_events() {
    printf("Events:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%d. %s\n", i+1, events[i].name);
    }
}

int main() {
    srand(time(NULL));

    add_event("First event");
    add_event("Second event");
    add_event("Third event");

    list_events();

    int choice;
    printf("Enter your choice: ");
    scanf("%d", &choice);

    travel_to_event(choice-1);

    return 0;
}