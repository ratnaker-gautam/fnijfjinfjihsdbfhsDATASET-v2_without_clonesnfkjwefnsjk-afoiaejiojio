//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100

typedef struct {
    int time;
    int type;
    int data;
} Event;

void add_event(Event* events, int num_events, int time, int type, int data) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Too many events.\n");
        exit(1);
    }
    events[num_events].time = time;
    events[num_events].type = type;
    events[num_events].data = data;
    num_events++;
}

int main() {
    srand(time(NULL));

    int num_events = 0;
    Event events[MAX_EVENTS];

    add_event(events, num_events, 0, 1, 5); // Start with 5 units of energy
    add_event(events, num_events, 10, 2, -3); // Lose 3 units of energy after 10 seconds
    add_event(events, num_events, 20, 1, 5); // Gain 5 units of energy after 20 seconds
    add_event(events, num_events, 30, 2, -2); // Lose 2 units of energy after 30 seconds
    add_event(events, num_events, 40, 1, 10); // Gain 10 units of energy after 40 seconds

    int current_time = 0;
    while (current_time <= 60) { // Simulate up to 60 seconds
        int next_event_time = events[0].time;
        if (next_event_time <= current_time) {
            if (events[0].type == 1) {
                printf("Gained %d units of energy at time %d.\n", events[0].data, current_time);
            } else {
                printf("Lost %d units of energy at time %d.\n", events[0].data, current_time);
            }
            num_events--;
            for (int i = 0; i < num_events; i++) {
                events[i] = events[i + 1];
            }
        } else {
            printf("Current time: %d\n", current_time);
        }
        current_time++;
    }

    return 0;
}