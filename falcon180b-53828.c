//Falcon-180B DATASET v1.0 Category: System event logger ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 256

typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full, dropping event.\n");
        return;
    }

    strncpy(events[event_count].message, message, MAX_EVENT_LENGTH);
    events[event_count].timestamp = time(NULL);

    event_count++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s (%ld)\n", events[i].message, events[i].timestamp);
    }
}

int main() {
    srand(time(NULL));

    // Simulate some events
    log_event("Program started.");
    for (int i = 0; i < 10; i++) {
        char message[MAX_EVENT_LENGTH];
        snprintf(message, MAX_EVENT_LENGTH, "Event %d occurred.", i+1);
        log_event(message);
        sleep(rand() % 5);
    }
    log_event("Program ended.");

    // Print the event log
    print_events();

    return 0;
}