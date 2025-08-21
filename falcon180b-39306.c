//Falcon-180B DATASET v1.0 Category: System event logger ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LOG_SIZE 1000
#define MAX_EVENT_SIZE 100

typedef struct {
    char event_type[MAX_EVENT_SIZE];
    char event_message[MAX_EVENT_SIZE];
    time_t event_time;
} Event;

typedef struct {
    Event events[MAX_LOG_SIZE];
    int num_events;
} EventLog;

void init_event_log(EventLog* log) {
    log->num_events = 0;
}

int add_event(EventLog* log, const char* event_type, const char* event_message) {
    if (log->num_events >= MAX_LOG_SIZE) {
        return -1;
    }

    Event event;
    strncpy(event.event_type, event_type, MAX_EVENT_SIZE);
    strncpy(event.event_message, event_message, MAX_EVENT_SIZE);
    event.event_time = time(NULL);

    log->events[log->num_events++] = event;

    return 0;
}

void print_event_log(const EventLog* log) {
    printf("Event Log:\n");
    printf("--------------------\n");

    for (int i = 0; i < log->num_events; i++) {
        printf("%-15s %-40s %s\n", log->events[i].event_type, log->events[i].event_message, ctime(&log->events[i].event_time));
    }

    printf("--------------------\n");
}

int main() {
    EventLog event_log;
    init_event_log(&event_log);

    int result = add_event(&event_log, "INFO", "Program started.");
    if (result == -1) {
        printf("Error: Event log is full.\n");
        return 1;
    }

    result = add_event(&event_log, "WARNING", "Low memory detected.");
    if (result == -1) {
        printf("Error: Event log is full.\n");
        return 1;
    }

    result = add_event(&event_log, "ERROR", "File not found.");
    if (result == -1) {
        printf("Error: Event log is full.\n");
        return 1;
    }

    print_event_log(&event_log);

    return 0;
}