//Falcon-180B DATASET v1.0 Category: System event logger ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void add_event(Event *events, int num_events, const char *event) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Event buffer is full\n");
        return;
    }

    strncpy(events[num_events].event, event, MAX_EVENT_SIZE - 1);
    events[num_events].event[MAX_EVENT_SIZE - 1] = '\0';
    events[num_events].timestamp = time(NULL);

    printf("Event added: %s\n", event);
    num_events++;
}

void log_events(Event *events, int num_events) {
    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].event);
    }
}

int main(void) {
    Event events[MAX_EVENTS];
    int num_events = 0;

    add_event(events, num_events, "Program started");

    while (1) {
        char input[MAX_EVENT_SIZE];
        printf("Enter event: ");
        fgets(input, MAX_EVENT_SIZE, stdin);

        if (strlen(input) == 0) {
            continue;
        }

        add_event(events, num_events, input);
    }

    log_events(events, num_events);

    return 0;
}