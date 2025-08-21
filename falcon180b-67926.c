//Falcon-180B DATASET v1.0 Category: System event logger ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_LENGTH 100
#define MAX_EVENTS 100

typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(char* message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full!\n");
        return;
    }

    strncpy(events[event_count].message, message, MAX_EVENT_LENGTH);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void print_events() {
    if (event_count == 0) {
        printf("No events to display.\n");
        return;
    }

    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

int main() {
    log_event("System started at ");
    log_event("The kingdom has been invaded!");
    log_event("The castle gates have been breached!");
    log_event("The knights have mounted their steeds!");
    log_event("The battle begins!");
    log_event("Victory for the kingdom!");

    print_events();

    return 0;
}