//Falcon-180B DATASET v1.0 Category: System event logger ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LOG_SIZE 1000

// Event struct to hold event data
typedef struct {
    char event_type[50];
    char event_msg[200];
    time_t event_time;
} Event;

// Event log struct to hold event log data
typedef struct {
    Event events[MAX_EVENT_LOG_SIZE];
    int event_count;
} EventLog;

// Function to initialize event log
void init_event_log(EventLog* event_log) {
    event_log->event_count = 0;
}

// Function to add event to event log
void add_event(EventLog* event_log, char* event_type, char* event_msg) {
    if (event_log->event_count >= MAX_EVENT_LOG_SIZE) {
        printf("Event log is full. Cannot add more events.\n");
        return;
    }

    strcpy(event_log->events[event_log->event_count].event_type, event_type);
    strcpy(event_log->events[event_log->event_count].event_msg, event_msg);
    event_log->events[event_log->event_count].event_time = time(NULL);

    event_log->event_count++;
}

// Function to display event log
void display_event_log(EventLog* event_log) {
    printf("Event log:\n");
    printf("--------------------\n");

    for (int i = 0; i < event_log->event_count; i++) {
        printf("Event type: %s\n", event_log->events[i].event_type);
        printf("Event message: %s\n", event_log->events[i].event_msg);
        printf("Event time: %s\n", ctime(&event_log->events[i].event_time));
        printf("\n");
    }
}

int main() {
    EventLog event_log;
    init_event_log(&event_log);

    add_event(&event_log, "Info", "Program started.");
    add_event(&event_log, "Warning", "Not enough memory.");
    add_event(&event_log, "Error", "File not found.");

    display_event_log(&event_log);

    return 0;
}