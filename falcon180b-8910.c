//Falcon-180B DATASET v1.0 Category: System event logger ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000 // Maximum number of events to track
#define EVENT_NAME_LEN 50 // Maximum length of event name

typedef struct {
    char name[EVENT_NAME_LEN]; // Event name
    int count; // Number of times the event occurred
    time_t first_time; // Time of the first occurrence
    time_t last_time; // Time of the last occurrence
} Event;

Event events[MAX_EVENTS]; // Array to store events
int num_events = 0; // Number of events currently being tracked

void add_event(char* name) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: Maximum number of events reached.\n");
        return;
    }

    strncpy(events[num_events].name, name, EVENT_NAME_LEN);
    events[num_events].count = 0;
    events[num_events].first_time = 0;
    events[num_events].last_time = 0;

    num_events++;
}

void log_event(char* name) {
    int i;

    for (i = 0; i < num_events; i++) {
        if (strcmp(events[i].name, name) == 0) {
            events[i].count++;

            if (events[i].first_time == 0) {
                events[i].first_time = time(NULL);
            }

            events[i].last_time = time(NULL);
            break;
        }
    }

    if (i == num_events) {
        add_event(name);
        i = num_events - 1;
    }
}

void print_events() {
    int i;

    printf("Event Name\tCount\tFirst Time\tLast Time\n");

    for (i = 0; i < num_events; i++) {
        printf("%-50s\t%d\t%s\t%s\n", events[i].name, events[i].count, ctime(&events[i].first_time), ctime(&events[i].last_time));
    }
}

int main() {
    add_event("Event 1");
    add_event("Event 2");

    log_event("Event 1");
    log_event("Event 2");
    log_event("Event 1");
    log_event("Event 1");

    print_events();

    return 0;
}