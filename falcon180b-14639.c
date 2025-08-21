//Falcon-180B DATASET v1.0 Category: System event logger ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LENGTH 100 // Maximum length of an event message
#define MAX_EVENTS 1000 // Maximum number of events to store

typedef struct {
    char message[MAX_EVENT_LENGTH]; // Event message
    time_t timestamp; // Timestamp of the event
} Event;

Event events[MAX_EVENTS]; // Array to store events
int num_events = 0; // Number of events stored

void log_event(const char* message) {
    if (num_events >= MAX_EVENTS) {
        printf("Event log is full.\n");
        return;
    }

    time_t now = time(NULL);
    strncpy(events[num_events].message, message, MAX_EVENT_LENGTH);
    events[num_events].timestamp = now;
    num_events++;

    printf("Event logged: %s\n", message);
}

void print_events() {
    if (num_events == 0) {
        printf("No events to display.\n");
        return;
    }

    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

int main() {
    log_event("Program started.");

    // Example code to generate events
    for (int i = 0; i < 10; i++) {
        sprintf(events[i].message, "Event %d", i);
        events[i].timestamp = time(NULL);
        num_events++;
    }

    print_events();

    return 0;
}