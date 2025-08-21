//Falcon-180B DATASET v1.0 Category: System event logger ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_EVENT_SIZE 256

// Struct to hold event information
typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Struct to hold log information
typedef struct {
    Event events[MAX_LOG_SIZE];
    int num_events;
} Log;

// Function to initialize log
void init_log(Log *log) {
    log->num_events = 0;
}

// Function to add event to log
void add_event(Log *log, char *event) {
    strncpy(log->events[log->num_events].event, event, MAX_EVENT_SIZE);
    log->events[log->num_events].timestamp = time(NULL);
    log->num_events++;
}

// Function to print log
void print_log(Log *log) {
    for (int i = 0; i < log->num_events; i++) {
        printf("%s - %ld\n", log->events[i].event, log->events[i].timestamp);
    }
}

// Main function
int main() {
    Log log;
    init_log(&log);

    add_event(&log, "Program started");

    // Simulate some events happening
    for (int i = 0; i < 10; i++) {
        char event[MAX_EVENT_SIZE];
        sprintf(event, "Event %d", i);
        add_event(&log, event);
        sleep(1);
    }

    add_event(&log, "Program ended");

    print_log(&log);

    return 0;
}