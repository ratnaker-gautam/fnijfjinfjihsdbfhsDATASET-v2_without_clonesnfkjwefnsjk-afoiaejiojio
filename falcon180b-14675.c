//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 100
#define MIN_EVENT_LENGTH 10

typedef struct {
    char event[MAX_EVENT_LENGTH];
    int count;
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void add_event(char *event) {
    event_t *e = NULL;
    int i;

    for (i = 0; i < num_events; i++) {
        e = &events[i];
        if (strcasecmp(e->event, event) == 0) {
            e->count++;
            return;
        }
    }

    if (num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    e = &events[num_events];
    strncpy(e->event, event, MIN_EVENT_LENGTH);
    e->count = 1;
    num_events++;
}

void print_events() {
    int i;

    for (i = 0; i < num_events; i++) {
        event_t *e = &events[i];
        printf("%-20s %d\n", e->event, e->count);
    }
}

int main() {
    char event[MAX_EVENT_LENGTH];
    int i;

    srand(time(NULL));
    for (i = 0; i < 10; i++) {
        sprintf(event, "Event %d", i);
        add_event(event);
    }

    print_events();

    return 0;
}