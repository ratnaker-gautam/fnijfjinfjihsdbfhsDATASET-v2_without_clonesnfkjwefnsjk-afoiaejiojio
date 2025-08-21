//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_EVENTS 1000
#define MAX_TIME 1000000000000000000LL // 10^16 - 1, maximum value for 64-bit signed integer

typedef struct {
    long long time;
    char *description;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void add_event(long long time, char *description) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Too many events.\n");
        exit(1);
    }
    events[num_events] = (Event) {time, strdup(description)};
    num_events++;
}

int main() {
    srand(time(NULL));
    add_event(0, "You are born.");
    add_event(6 * 365 * 24 * 60 * 60 * 1000000000LL, "You invent a time machine.");
    add_event(9 * 365 * 24 * 60 * 60 * 1000000000LL, "You travel back to the day you were born.");
    add_event(15 * 365 * 24 * 60 * 60 * 1000000000LL, "You accidentally change something in the past.");
    add_event(20 * 365 * 24 * 60 * 60 * 1000000000LL, "You return to the present and find everything has changed.");

    long long current_time = 0;
    while (current_time < MAX_TIME) {
        Event *event = NULL;
        for (int i = 0; i < num_events; i++) {
            if (events[i].time == current_time) {
                event = &events[i];
                break;
            } else if (events[i].time > current_time) {
                event = &events[i - 1];
                break;
            }
        }
        if (event == NULL) {
            printf("Nothing happens.\n");
        } else {
            printf("%s\n", event->description);
        }
        current_time++;
    }

    return 0;
}