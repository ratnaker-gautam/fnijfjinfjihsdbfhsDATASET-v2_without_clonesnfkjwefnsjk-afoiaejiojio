//Falcon-180B DATASET v1.0 Category: System event logger ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LENGTH 512
#define MAX_EVENTS 1000
#define MAX_EVENT_NAME_LENGTH 32
#define MAX_EVENT_VALUE_LENGTH 128

typedef struct {
    char name[MAX_EVENT_NAME_LENGTH];
    char value[MAX_EVENT_VALUE_LENGTH];
    time_t timestamp;
} Event;

int num_events = 0;
Event events[MAX_EVENTS];

void log_event(char* name, char* value) {
    if (num_events >= MAX_EVENTS) {
        printf("Event buffer is full.\n");
        return;
    }

    strncpy(events[num_events].name, name, MAX_EVENT_NAME_LENGTH);
    strncpy(events[num_events].value, value, MAX_EVENT_VALUE_LENGTH);

    time_t now = time(NULL);
    events[num_events].timestamp = now;

    num_events++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s = %s (%ld)\n", events[i].name, events[i].value, events[i].timestamp);
    }
}

int main() {
    // Example usage
    log_event("CPU usage", "50%");
    log_event("Memory usage", "100MB");

    print_events();

    return 0;
}