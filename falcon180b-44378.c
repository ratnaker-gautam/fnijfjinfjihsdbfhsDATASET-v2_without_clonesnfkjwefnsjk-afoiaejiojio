//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_SIZE 1024

typedef struct {
    char *event;
    int type;
} Event;

void add_event(Event *events, int num_events, const char *event, int type) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Event buffer is full.\n");
        return;
    }

    int event_size = strlen(event) + 1;
    if (event_size > MAX_EVENT_SIZE) {
        printf("Error: Event is too large.\n");
        return;
    }

    events[num_events].event = malloc(event_size);
    if (events[num_events].event == NULL) {
        printf("Error: Failed to allocate memory for event.\n");
        return;
    }

    strcpy(events[num_events].event, event);
    events[num_events].type = type;

    num_events++;
}

void print_events(Event *events, int num_events) {
    printf("Events:\n");
    for (int i = 0; i < num_events; i++) {
        printf("Type: %d, Event: %s\n", events[i].type, events[i].event);
    }
}

int main() {
    Event events[MAX_EVENTS];
    int num_events = 0;

    add_event(events, num_events, "Login attempt from unknown IP address", 1);
    add_event(events, num_events, "Multiple failed login attempts from same IP address", 2);
    add_event(events, num_events, "Large file transfer detected", 3);

    print_events(events, num_events);

    return 0;
}