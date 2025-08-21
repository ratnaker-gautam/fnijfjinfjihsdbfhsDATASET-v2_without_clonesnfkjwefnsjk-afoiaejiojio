//Falcon-180B DATASET v1.0 Category: System event logger ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_NAME_LENGTH 50

typedef struct {
    char name[MAX_EVENT_NAME_LENGTH];
    double value;
    int index;
} Event;

void log_event(Event* events, int num_events, char* name, double value) {
    int i;
    for (i = 0; i < num_events; i++) {
        if (strcmp(events[i].name, name) == 0) {
            events[i].value += value;
            return;
        }
    }
    if (num_events >= MAX_EVENTS) {
        printf("Error: maximum number of events reached.\n");
        return;
    }
    strcpy(events[num_events].name, name);
    events[num_events].value = value;
    events[num_events].index = num_events;
    num_events++;
}

void print_events(Event* events, int num_events) {
    int i;
    for (i = 0; i < num_events; i++) {
        printf("%s: %.2f\n", events[i].name, events[i].value);
    }
}

int main() {
    int num_events = 0;
    Event events[MAX_EVENTS];

    log_event(events, num_events, "Math", 1.0);
    log_event(events, num_events, "Science", 2.0);
    log_event(events, num_events, "Math", 3.0);
    log_event(events, num_events, "Science", 4.0);

    print_events(events, num_events);

    return 0;
}