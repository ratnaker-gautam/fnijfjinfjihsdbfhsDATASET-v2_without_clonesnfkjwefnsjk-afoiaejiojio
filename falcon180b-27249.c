//Falcon-180B DATASET v1.0 Category: System event logger ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LENGTH 100
#define MAX_EVENT_NUMBER 100
#define MAX_EVENT_MESSAGE_LENGTH 200

// event structure
typedef struct {
    char message[MAX_EVENT_MESSAGE_LENGTH];
    time_t timestamp;
} Event;

// event log structure
typedef struct {
    Event events[MAX_EVENT_NUMBER];
    int current_event;
} EventLog;

// initialize event log
void init_event_log(EventLog* log) {
    memset(log, 0, sizeof(EventLog));
}

// add event to log
void add_event(EventLog* log, const char* message) {
    if (log->current_event >= MAX_EVENT_NUMBER) {
        printf("Event log is full.\n");
        return;
    }

    strncpy(log->events[log->current_event].message, message, MAX_EVENT_MESSAGE_LENGTH);
    log->events[log->current_event].timestamp = time(NULL);
    log->current_event++;
}

// print event log
void print_event_log(EventLog* log) {
    printf("Event log:\n");
    for (int i = 0; i < log->current_event; i++) {
        printf("%s - %s\n", ctime(&log->events[i].timestamp), log->events[i].message);
    }
}

int main() {
    EventLog log;
    init_event_log(&log);

    add_event(&log, "Program started.");
    add_event(&log, "Initialized variables.");
    add_event(&log, "Performed calculations.");
    add_event(&log, "Printed results.");

    print_event_log(&log);

    return 0;
}