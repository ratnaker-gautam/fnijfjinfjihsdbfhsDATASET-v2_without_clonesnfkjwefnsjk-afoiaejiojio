//Falcon-180B DATASET v1.0 Category: System event logger ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 10000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} event_t;

event_t events[MAX_EVENTS];
int num_events = 0;

void add_event(char* event_str) {
    if (num_events >= MAX_EVENTS) {
        printf("Event buffer full!\n");
        return;
    }

    strncpy(events[num_events].event, event_str, MAX_EVENT_SIZE);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

int main() {
    printf("Starting event logger...\n");

    add_event("Program started");

    while (1) {
        char input[MAX_EVENT_SIZE];
        printf("Enter an event to log: ");
        fgets(input, MAX_EVENT_SIZE, stdin);

        add_event(input);

        if (strstr(input, "stop")) {
            break;
        }
    }

    print_events();

    return 0;
}