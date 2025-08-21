//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_EVENTS 100
#define TIME_STEP 1
#define LIGHT_SPEED 299792458.0

struct event {
    int time;
    int x, y, z;
};

void add_event(struct event *events, int *num_events, int time, int x, int y, int z) {
    if (*num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        exit(1);
    }
    events[*num_events].time = time;
    events[*num_events].x = x;
    events[*num_events].y = y;
    events[*num_events].z = z;
    (*num_events)++;
}

void time_travel(int start_time, int end_time, struct event events[], int num_events) {
    double dt = TIME_STEP;
    int t = start_time;
    while (t <= end_time) {
        for (int i = 0; i < num_events; i++) {
            if (events[i].time == t) {
                printf("Event at time %d: (%d, %d, %d)\n", t, events[i].x, events[i].y, events[i].z);
            }
        }
        t += dt;
    }
}

int main() {
    srand(time(NULL));
    int num_events = 0;
    struct event events[MAX_EVENTS];
    add_event(events, &num_events, 0, 0, 0, 0);
    add_event(events, &num_events, 100, 1, 0, 0);
    add_event(events, &num_events, 200, 0, 1, 0);
    add_event(events, &num_events, 300, -1, 0, 0);
    add_event(events, &num_events, 400, 0, 0, 1);
    add_event(events, &num_events, 500, 0, -1, 0);
    time_travel(0, 500, events, num_events);
    return 0;
}