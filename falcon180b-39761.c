//Falcon-180B DATASET v1.0 Category: System event logger ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_NAME_LENGTH 100
#define MAX_EVENT_DATA_LENGTH 500

typedef struct {
    char name[MAX_EVENT_NAME_LENGTH];
    char data[MAX_EVENT_DATA_LENGTH];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(char* name, char* data) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full, cannot log event.\n");
        return;
    }

    strncpy(events[event_count].name, name, MAX_EVENT_NAME_LENGTH);
    strncpy(events[event_count].data, data, MAX_EVENT_DATA_LENGTH);
    events[event_count].timestamp = time(NULL);

    event_count++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("Name: %s\nData: %s\nTimestamp: %ld\n\n", events[i].name, events[i].data, events[i].timestamp);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 10; i++) {
        char name[MAX_EVENT_NAME_LENGTH];
        char data[MAX_EVENT_DATA_LENGTH];

        sprintf(name, "Event %d", i);
        sprintf(data, "Random data %d", rand() % 100);

        log_event(name, data);
    }

    print_events();

    return 0;
}