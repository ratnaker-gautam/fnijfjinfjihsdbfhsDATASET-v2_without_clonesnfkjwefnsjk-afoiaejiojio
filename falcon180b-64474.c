//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_TIME 10000

typedef struct {
    int type;
    int time;
    int data;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void add_event(int type, int time, int data) {
    if (event_count >= MAX_EVENTS) {
        printf("Error: Event limit reached.\n");
        return;
    }

    events[event_count].type = type;
    events[event_count].time = time;
    events[event_count].data = data;

    event_count++;
}

void travel(int target_time) {
    int current_time = 0;
    while (current_time < target_time) {
        int next_event_time = 0;
        for (int i = 0; i < event_count; i++) {
            if (events[i].time > current_time && events[i].time < next_event_time) {
                next_event_time = events[i].time;
            }
        }

        if (next_event_time == 0) {
            printf("Error: No events found.\n");
            return;
        }

        current_time = next_event_time;

        switch (events[event_count - 1].type) {
            case 1:
                printf("You traveled back in time.\n");
                break;
            case 2:
                printf("You traveled forward in time.\n");
                break;
            case 3:
                printf("You changed the timeline.\n");
                break;
            default:
                printf("Unknown event.\n");
                break;
        }

        event_count--;
    }

    printf("You reached the target time.\n");
}

int main() {
    srand(time(NULL));

    add_event(1, 100, 1);
    add_event(2, 200, 2);
    add_event(3, 300, 3);

    int target_time = rand() % MAX_TIME;

    travel(target_time);

    return 0;
}