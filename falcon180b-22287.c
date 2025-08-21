//Falcon-180B DATASET v1.0 Category: System event logger ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 256
#define MAX_EVENT_COUNT 100

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

typedef struct {
    Event events[MAX_EVENT_COUNT];
    int count;
} EventLog;

void init_event_log(EventLog* log) {
    memset(log, 0, sizeof(EventLog));
}

int add_event(EventLog* log, const char* event) {
    if (log->count >= MAX_EVENT_COUNT) {
        return -1;
    }

    strncpy(log->events[log->count].event, event, MAX_EVENT_SIZE);
    log->events[log->count].timestamp = time(NULL);
    log->count++;

    return 0;
}

void print_event_log(const EventLog* log) {
    printf("Event Log:\n");
    printf("------------------------\n");
    for (int i = 0; i < log->count; i++) {
        printf("%s - %s\n", log->events[i].event, ctime(&log->events[i].timestamp));
    }
}

int main() {
    EventLog event_log;
    init_event_log(&event_log);

    add_event(&event_log, "Program started");
    add_event(&event_log, "Initialized variables");
    add_event(&event_log, "Performed calculations");
    add_event(&event_log, "Printed results");

    print_event_log(&event_log);

    return 0;
}