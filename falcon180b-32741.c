//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TIME_TRAVEL 1000000
#define MAX_NUM_EVENTS 1000000
#define MAX_EVENTS_PER_TIME 100

typedef struct {
    int time;
    int event_type;
    int event_data;
} Event;

void add_event(Event* events, int num_events, int time, int event_type, int event_data) {
    if (num_events >= MAX_NUM_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        exit(1);
    }
    events[num_events].time = time;
    events[num_events].event_type = event_type;
    events[num_events].event_data = event_data;
    num_events++;
}

void print_events(Event* events, int num_events) {
    for (int i = 0; i < num_events; i++) {
        printf("Time: %d, Event Type: %d, Event Data: %d\n", events[i].time, events[i].event_type, events[i].event_data);
    }
}

int main() {
    srand(time(NULL));
    Event events[MAX_NUM_EVENTS];
    int num_events = 0;

    // Add initial event
    add_event(events, num_events, 0, 0, 0);

    // Travel through time
    int current_time = 0;
    while (current_time < MAX_TIME_TRAVEL) {
        int event_count = rand() % MAX_EVENTS_PER_TIME + 1;
        for (int i = 0; i < event_count; i++) {
            int time_diff = rand() % (current_time + 1);
            int event_type = rand() % 10;
            int event_data = rand() % 100;
            add_event(events, num_events, current_time + time_diff, event_type, event_data);
        }
        current_time += event_count;
    }

    // Print events
    print_events(events, num_events);

    return 0;
}