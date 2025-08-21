//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_TIME_TRAVEL 1000

typedef struct {
    int time;
    int event_id;
} Event;

int main() {
    srand(time(NULL));

    int num_events = rand() % MAX_EVENTS + 1;
    Event events[MAX_EVENTS];

    for (int i = 0; i < num_events; i++) {
        events[i].time = rand() % MAX_TIME_TRAVEL + 1;
        events[i].event_id = i;
    }

    int num_time_travels = rand() % MAX_TIME_TRAVEL + 1;
    int time_travels[MAX_TIME_TRAVEL];

    for (int i = 0; i < num_time_travels; i++) {
        time_travels[i] = rand() % MAX_TIME_TRAVEL + 1;
    }

    int current_time = 1;
    int num_events_visited = 0;

    for (int i = 0; i < num_time_travels; i++) {
        for (int j = 0; j < num_events; j++) {
            if (events[j].time == time_travels[i]) {
                printf("At time %d, event %d occurred\n", events[j].time, events[j].event_id);
                num_events_visited++;
            }
        }
        current_time = time_travels[i];
    }

    if (num_events_visited == num_events) {
        printf("You have successfully visited all events!\n");
    } else {
        printf("You missed some events.\n");
    }

    return 0;
}