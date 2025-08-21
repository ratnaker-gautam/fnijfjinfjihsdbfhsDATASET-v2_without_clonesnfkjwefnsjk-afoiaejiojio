//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_EVENTS 1000
#define MAX_TIME 1000000 // 1 million seconds

struct event {
    int time;
    int type;
};

int main() {
    srand(time(NULL)); // seed the random number generator with the current time

    struct event events[MAX_EVENTS];
    int num_events = 0;

    int current_time = 0;
    int last_event_time = -1;

    while (num_events < MAX_EVENTS) {
        int event_type = rand() % 3; // 0 = travel back in time, 1 = travel forward in time, 2 = no travel

        if (event_type == 0 || event_type == 1) {
            int event_time = rand() % MAX_TIME;

            if (event_type == 0) {
                event_time = current_time - event_time;
            }

            if (event_time > current_time && event_time > last_event_time) {
                events[num_events].time = event_time;
                events[num_events].type = event_type;
                num_events++;
            }
        }

        current_time++;

        if (current_time == MAX_TIME) {
            break;
        }
    }

    printf("Time travel events:\n");

    for (int i = 0; i < num_events; i++) {
        int event_time = events[i].time;
        int event_type = events[i].type;

        if (event_type == 0) {
            printf("Travel back in time to %d seconds ago.\n", event_time);
        } else if (event_type == 1) {
            printf("Travel forward in time to %d seconds from now.\n", event_time);
        } else {
            printf("No time travel at %d seconds.\n", event_time);
        }
    }

    return 0;
}