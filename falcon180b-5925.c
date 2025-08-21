//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define MAX_EVENTS 1000
#define MAX_EVENTS_PER_SEC 100
#define THRESHOLD 0.5

struct event {
    time_t timestamp;
    int count;
};

struct event events[MAX_EVENTS];
int event_index = 0;
double event_rate = 0.0;
double threshold_rate = THRESHOLD * MAX_EVENTS_PER_SEC;

void update_event_rate() {
    int i;
    int count = 0;
    double sum = 0.0;

    for (i = 0; i < MAX_EVENTS; i++) {
        if (events[i].timestamp > (time(NULL) - 10)) {
            count++;
            sum += events[i].count;
        }
    }

    event_rate = sum / count;
}

int is_intrusion() {
    return event_rate >= threshold_rate;
}

void handle_event(int count) {
    events[event_index].timestamp = time(NULL);
    events[event_index].count = count;
    event_index = (event_index + 1) % MAX_EVENTS;

    update_event_rate();
}

int main() {
    srand(time(NULL));

    int i;
    for (i = 0; i < MAX_EVENTS; i++) {
        events[i].timestamp = 0;
        events[i].count = 0;
    }

    event_index = 0;
    event_rate = 0.0;

    int num_events = 1000;
    int max_events_per_sec = 100;

    while (1) {
        int count = rand() % 10 + 1;
        if (count > max_events_per_sec) {
            count = max_events_per_sec;
        }

        if (event_index == 0) {
            event_rate = count;
        }

        if (event_index >= MAX_EVENTS) {
            event_index = 0;
        }

        if (is_intrusion()) {
            printf("Intrusion detected!\n");
        }

        handle_event(count);

        if (num_events == 0) {
            break;
        }

        num_events--;
    }

    return 0;
}