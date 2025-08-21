//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100

struct event {
    time_t time;
    void (*function)();
};

void travel_to_past(void) {
    printf("Traveling to the past...\n");
}

void travel_to_future(void) {
    printf("Traveling to the future...\n");
}

int main(int argc, char *argv[]) {
    struct event events[MAX_EVENTS];
    int num_events = 0;

    // Add events
    add_event(&events, &num_events, travel_to_past, time(NULL) + 60);
    add_event(&events, &num_events, travel_to_future, time(NULL) + 120);

    // Simulate time travel
    while (num_events > 0) {
        time_t current_time = time(NULL);

        for (int i = 0; i < num_events; i++) {
            if (events[i].time <= current_time) {
                events[i].function();
                remove_event(&events, &num_events, i);
            }
        }

        sleep(1);
    }

    return 0;
}

void add_event(struct event *events, int *num_events, void (*function)(), time_t time) {
    if (*num_events >= MAX_EVENTS) {
        printf("Maximum number of events reached.\n");
        return;
    }

    events[*num_events].time = time;
    events[*num_events].function = function;
    (*num_events)++;
}

void remove_event(struct event *events, int *num_events, int index) {
    for (int i = index; i < *num_events - 1; i++) {
        events[i] = events[i + 1];
    }

    (*num_events)--;
}