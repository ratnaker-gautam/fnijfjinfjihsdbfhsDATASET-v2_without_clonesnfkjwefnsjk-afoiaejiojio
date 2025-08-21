//Falcon-180B DATASET v1.0 Category: System event logger ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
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

// Function prototypes
void log_event(EventLog* log, char* message);
void print_event_log(EventLog* log);

// Main function
int main() {
    EventLog log = {0};

    // Initialize random seed
    srand(time(NULL));

    // Simulate some events
    for (int i = 0; i < 10; i++) {
        char message[MAX_EVENT_SIZE];
        sprintf(message, "Event %d", i);
        log_event(&log, message);
        sleep(rand() % 5);
    }

    // Print event log
    print_event_log(&log);

    return 0;
}

// Log an event
void log_event(EventLog* log, char* message) {
    if (log->num_events >= MAX_EVENTS) {
        return;
    }

    strncpy(log->events[log->num_events].message, message, MAX_EVENT_SIZE - 1);
    log->events[log->num_events].message[MAX_EVENT_SIZE - 1] = '\0';
    log->events[log->num_events].timestamp = time(NULL);
    log->num_events++;
}

// Print event log
void print_event_log(EventLog* log) {
    if (log->num_events == 0) {
        printf("No events logged.\n");
        return;
    }

    printf("Event log:\n");
    printf("--------------------\n");
    for (int i = 0; i < log->num_events; i++) {
        printf("%s - %s\n", ctime(&log->events[i].timestamp), log->events[i].message);
    }
    printf("--------------------\n");
}