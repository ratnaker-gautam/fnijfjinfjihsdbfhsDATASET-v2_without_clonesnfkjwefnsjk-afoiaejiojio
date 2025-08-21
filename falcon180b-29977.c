//Falcon-180B DATASET v1.0 Category: System event logger ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_SIZE 1000

struct event {
    char type[20];
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
};

int event_count = 0;
struct event events[MAX_EVENTS];

void log_event(char *type, char *message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full!\n");
        return;
    }

    strncpy(events[event_count].type, type, 20);
    strncpy(events[event_count].message, message, MAX_EVENT_SIZE);
    events[event_count].timestamp = time(NULL);

    event_count++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s: %s - %ld\n", events[i].type, events[i].message, events[i].timestamp);
    }
}

int main() {
    log_event("INFO", "Program started");

    // Do some stuff here

    log_event("WARNING", "Something went wrong");

    // Do some more stuff here

    log_event("ERROR", "Program crashed");

    print_events();

    return 0;
}