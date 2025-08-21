//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_EVENTS 1000
#define MAX_TIME 1000000

typedef struct {
    int time;
    char *description;
} event;

event events[MAX_EVENTS];
int num_events = 0;

void add_event(int time, char *description) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Too many events.\n");
        exit(1);
    }
    events[num_events].time = time;
    events[num_events].description = strdup(description);
    num_events++;
}

int compare_events(const void *a, const void *b) {
    event *e1 = (event *)a;
    event *e2 = (event *)b;
    return e1->time - e2->time;
}

void print_events() {
    qsort(events, num_events, sizeof(event), compare_events);
    for (int i = 0; i < num_events; i++) {
        printf("%d: %s\n", events[i].time, events[i].description);
    }
}

int main() {
    srand(time(NULL));
    add_event(0, "You are born.");
    add_event(6, "You start school.");
    add_event(12, "You graduate high school.");
    add_event(18, "You go to college.");
    add_event(24, "You get your first job.");
    add_event(30, "You get married.");
    add_event(36, "You have a child.");
    add_event(42, "You retire.");
    add_event(48, "You travel the world.");
    add_event(54, "You become a grandparent.");
    add_event(60, "You pass away.");

    int current_time = 0;
    while (current_time < MAX_TIME) {
        printf("Current time: %d\n", current_time);
        print_events();
        int event_time = events[0].time;
        if (event_time > current_time) {
            printf("Waiting for next event...\n");
            current_time = event_time;
        } else {
            printf("Event at time %d: %s\n", event_time, events[0].description);
            current_time = event_time + rand() % 6;
            qsort(events, num_events, sizeof(event), compare_events);
        }
    }

    return 0;
}