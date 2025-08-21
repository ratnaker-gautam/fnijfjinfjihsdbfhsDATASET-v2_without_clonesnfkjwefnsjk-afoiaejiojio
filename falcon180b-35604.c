//Falcon-180B DATASET v1.0 Category: System event logger ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 50

typedef struct {
    char event[EVENT_SIZE];
    time_t timestamp;
} event_t;

event_t events[MAX_EVENTS];
int event_count = 0;

void log_event(char* event) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full! Cannot log event.\n");
        return;
    }

    strncpy(events[event_count].event, event, EVENT_SIZE);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %ld\n", events[i].event, events[i].timestamp);
    }
}

int main() {
    srand(time(NULL));

    log_event("Program started.");

    for (int i = 0; i < 10; i++) {
        char event[EVENT_SIZE];
        sprintf(event, "Event %d", i+1);
        log_event(event);

        int random_number = rand() % 100;
        if (random_number == 42) {
            printf("The answer to life, the universe, and everything has been found!\n");
        }
    }

    print_events();

    return 0;
}