//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LEN 256

typedef struct {
    time_t timestamp;
    char event[MAX_EVENT_LEN];
} EventLog;

EventLog events[MAX_EVENTS];
int log_index = 0;

void log_event(const char *event_str) {
    if (log_index >= MAX_EVENTS) {
        printf("Event log is full.\n");
        return;
    }

    struct tm *timeinfo;
    time_t now = time(NULL);
    timeinfo = localtime(&now);

    strncpy(events[log_index].event, event_str, MAX_EVENT_LEN);
    events[log_index].timestamp = now;
    log_index++;

    printf("Logged event at %s: %s\n", asctime(timeinfo), event_str);
}

int main() {
    log_event("Program started.");

    // Perform some tasks here.

    log_event("Task 1 completed.");
    log_event("Task 2 failed.");

    for (int i = 0; i < log_index; i++) {
        struct tm *timeinfo;
        time_t current_time = events[i].timestamp;
        timeinfo = localtime(&current_time);

        printf("Event at %s: %s\n", asctime(timeinfo), events[i].event);
    }

    return 0;
}