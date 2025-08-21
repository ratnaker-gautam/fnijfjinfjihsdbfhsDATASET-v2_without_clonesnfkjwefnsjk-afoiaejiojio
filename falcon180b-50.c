//Falcon-180B DATASET v1.0 Category: System event logger ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

// Event structure
typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Event log structure
typedef struct {
    Event events[MAX_EVENTS];
    int num_events;
} EventLog;

// Function to initialize the event log
void init_event_log(EventLog* log) {
    log->num_events = 0;
}

// Function to add an event to the log
void add_event(EventLog* log, const char* message) {
    if (log->num_events >= MAX_EVENTS) {
        fprintf(stderr, "Event log is full. Cannot add more events.\n");
        return;
    }

    time_t now = time(NULL);
    strncpy(log->events[log->num_events].message, message, MAX_EVENT_SIZE);
    log->events[log->num_events].timestamp = now;
    log->num_events++;
}

// Function to print the event log
void print_event_log(const EventLog* log) {
    if (log->num_events == 0) {
        printf("Event log is empty.\n");
        return;
    }

    printf("Event log:\n");
    for (int i = 0; i < log->num_events; i++) {
        printf("[%ld] %s\n", log->events[i].timestamp, log->events[i].message);
    }
}

// Main function
int main() {
    EventLog log;
    init_event_log(&log);

    add_event(&log, "Program started.");

    int num;
    printf("Enter a number: ");
    scanf("%d", &num);

    if (num == 42) {
        add_event(&log, "The answer to life, the universe, and everything has been found.");
    } else {
        add_event(&log, "The entered number is not 42.");
    }

    print_event_log(&log);

    return 0;
}