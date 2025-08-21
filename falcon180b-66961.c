//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define TIME_LIMIT 10
#define TIME_STEP 1
#define MAX_EVENTS 100

typedef struct {
    int time;
    char *description;
} Event;

void print_event(Event e) {
    printf("%d: %s\n", e.time, e.description);
}

int compare_events(const void *a, const void *b) {
    Event e1 = *(Event*)a;
    Event e2 = *(Event*)b;
    return (e1.time - e2.time);
}

int main() {
    srand(time(NULL));

    Event events[MAX_EVENTS];
    int num_events = 0;

    Event start_event = {0, "You start your time travel journey"};
    events[num_events++] = start_event;

    for (int i = 1; i <= TIME_LIMIT; i++) {
        int event_type = rand() % 3;
        switch (event_type) {
            case 0:
                Event normal_event = {i, "Nothing interesting happens"};
                events[num_events++] = normal_event;
                break;
            case 1:
                Event good_event = {i, "You meet your future self and gain valuable advice"};
                events[num_events++] = good_event;
                break;
            case 2:
                Event bad_event = {i, "You accidentally change history and create a paradox"};
                events[num_events++] = bad_event;
                break;
        }
    }

    Event end_event = {TIME_LIMIT, "Your time travel journey ends"};
    events[num_events++] = end_event;

    qsort(events, num_events, sizeof(Event), compare_events);

    for (int i = 0; i < num_events; i++) {
        print_event(events[i]);
    }

    return 0;
}