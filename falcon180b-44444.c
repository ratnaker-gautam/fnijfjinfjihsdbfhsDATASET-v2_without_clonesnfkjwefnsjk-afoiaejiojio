//Falcon-180B DATASET v1.0 Category: System event logger ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_LOG_SIZE 1000

// Event structure
typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Log structure
typedef struct {
    Event events[MAX_LOG_SIZE];
    int num_events;
} Log;

// Function prototypes
void log_event(Log* log, char* event);
void print_log(Log* log);

int main() {
    Log log = { { { 0 } }, 0 }; // Initialize log with empty events

    while (1) {
        printf("Enter an event: ");
        char event[MAX_EVENT_SIZE];
        fgets(event, MAX_EVENT_SIZE, stdin);
        log_event(&log, event);
    }

    return 0;
}

void log_event(Log* log, char* event) {
    time_t now = time(NULL);
    strncpy(log->events[log->num_events].event, event, MAX_EVENT_SIZE);
    log->events[log->num_events].timestamp = now;
    log->num_events++;
}

void print_log(Log* log) {
    printf("Log:\n");
    for (int i = 0; i < log->num_events; i++) {
        printf("%s - %s\n", ctime(&log->events[i].timestamp), log->events[i].event);
    }
}