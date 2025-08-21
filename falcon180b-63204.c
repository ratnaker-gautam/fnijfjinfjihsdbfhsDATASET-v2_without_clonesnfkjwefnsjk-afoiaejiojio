//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100

struct event {
    time_t time;
    int type;
    int data;
};

void add_event(struct event *events, int num_events, int type, int data, time_t time) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: too many events.\n");
        exit(1);
    }

    events[num_events].time = time;
    events[num_events].type = type;
    events[num_events].data = data;
    num_events++;
}

void print_events(struct event *events, int num_events) {
    for (int i = 0; i < num_events; i++) {
        printf("%ld: ", events[i].time);

        switch (events[i].type) {
            case 1:
                printf("message received from the future: %d\n", events[i].data);
                break;
            case 2:
                printf("time machine activated\n");
                break;
            case 3:
                printf("time machine deactivated\n");
                break;
            default:
                printf("unknown event\n");
        }
    }
}

int main() {
    struct event events[MAX_EVENTS];
    int num_events = 0;

    add_event(events, num_events, 1, 42, 1609459200); // message from the future
    add_event(events, num_events, 2, 0, 1609462800); // time machine activated
    add_event(events, num_events, 3, 0, 1609466400); // time machine deactivated

    print_events(events, num_events);

    return 0;
}