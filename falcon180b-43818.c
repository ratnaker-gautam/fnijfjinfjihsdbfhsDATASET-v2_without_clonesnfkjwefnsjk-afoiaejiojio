//Falcon-180B DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 80

struct event {
    char description[MAX_EVENT_LENGTH];
    time_t timestamp;
};

void add_event(struct event* events, int num_events, char* description) {
    if (num_events >= MAX_EVENTS) {
        printf("Event log is full, cannot add more events.\n");
        return;
    }

    strncpy(events[num_events].description, description, MAX_EVENT_LENGTH);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events(struct event* events, int num_events) {
    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].description);
    }
}

int main() {
    struct event events[MAX_EVENTS];
    int num_events = 0;

    add_event(events, num_events, "Program started.");

    while (1) {
        char input[MAX_EVENT_LENGTH];
        printf("Enter an event to log: ");
        fgets(input, MAX_EVENT_LENGTH, stdin);

        if (strcmp(input, "quit") == 0) {
            break;
        }

        add_event(events, num_events, input);
    }

    print_events(events, num_events);

    return 0;
}