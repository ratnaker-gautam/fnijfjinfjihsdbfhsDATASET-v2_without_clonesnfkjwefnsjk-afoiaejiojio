//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_TIME 1000

typedef struct {
    int time;
    char *description;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void add_event(int time, char *description) {
    if (num_events >= MAX_EVENTS) {
        fprintf(stderr, "Error: Too many events.\n");
        exit(1);
    }
    events[num_events].time = time;
    events[num_events].description = description;
    num_events++;
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%d: %s\n", events[i].time, events[i].description);
    }
}

void simulate(int start, int end) {
    int current_time = start;
    while (current_time <= end) {
        for (int i = 0; i < num_events; i++) {
            if (events[i].time == current_time) {
                printf("%d: %s\n", current_time, events[i].description);
            }
        }
        current_time++;
    }
}

int main() {
    srand(time(NULL));

    add_event(10, "Wake up");
    add_event(20, "Eat breakfast");
    add_event(30, "Go to work");
    add_event(40, "Have lunch");
    add_event(50, "Go home");
    add_event(60, "Eat dinner");
    add_event(70, "Watch TV");
    add_event(80, "Go to bed");

    simulate(0, MAX_TIME);

    return 0;
}