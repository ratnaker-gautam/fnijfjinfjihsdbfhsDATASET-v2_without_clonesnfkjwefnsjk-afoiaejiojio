//Falcon-180B DATASET v1.0 Category: System event logger ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000
#define EVENT_LENGTH 50

typedef struct {
    char event[EVENT_LENGTH];
    time_t timestamp;
} Event;

int num_events = 0;
Event events[MAX_EVENTS];

void log_event(char *event) {
    if (num_events >= MAX_EVENTS) {
        printf("Event buffer full\n");
        return;
    }

    strncpy(events[num_events].event, event, EVENT_LENGTH);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events() {
    if (num_events == 0) {
        printf("No events to display\n");
        return;
    }

    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

int main() {
    char input[100];
    printf("Welcome to the Retro Event Logger\n");

    while (1) {
        printf("\nEnter an event to log or type 'quit' to exit: ");
        fgets(input, 100, stdin);

        if (strcmp(input, "quit") == 0) {
            break;
        }

        log_event(input);
    }

    print_events();

    return 0;
}