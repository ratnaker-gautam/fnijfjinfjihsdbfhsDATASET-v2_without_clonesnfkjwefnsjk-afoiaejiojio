//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_LENGTH 256
#define MAX_EVENT_NUMBER 100

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

Event events[MAX_EVENT_NUMBER];
int event_count = 0;

void log_event(char* event_text) {
    strncpy(events[event_count].event, event_text, MAX_EVENT_LENGTH);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void print_events() {
    printf("Event Log:\n");
    printf("-------------\n");
    for(int i = 0; i < event_count; i++) {
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
    printf("-------------\n");
}

int main() {
    log_event("Program started");
    log_event("Initializing system");
    log_event("Loading configuration");
    log_event("Connecting to database");
    log_event("Starting main loop");

    for(int i = 0; i < 5; i++) {
        printf("Doing work...\n");
        sleep(1);
    }

    log_event("Exiting main loop");
    log_event("Disconnecting from database");
    log_event("Saving configuration");
    log_event("Shutting down system");

    print_events();

    return 0;
}