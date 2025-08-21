//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 512
#define MAX_EVENT_PER_SECOND 100
#define EVENT_FILE "events.log"

// Struct to hold event data
typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

// Global variables
FILE *event_file = NULL;
Event events[MAX_EVENT_PER_SECOND];
int event_index = 0;

// Function to initialize the event logger
void init_event_logger() {
    event_file = fopen(EVENT_FILE, "w");
    if (event_file == NULL) {
        fprintf(stderr, "Error: Unable to open event file.\n");
        exit(1);
    }
}

// Function to log an event
void log_event(const char *message) {
    if (event_index >= MAX_EVENT_PER_SECOND) {
        fprintf(stderr, "Warning: Event buffer full.\n");
        return;
    }

    strncpy(events[event_index].message, message, MAX_EVENT_SIZE);
    events[event_index].timestamp = time(NULL);
    event_index++;

    if (event_index == 1) {
        fprintf(event_file, "Timestamp\tMessage\n");
    }

    fprintf(event_file, "%ld\t%s\n", events[event_index - 1].timestamp, events[event_index - 1].message);
}

// Function to close the event logger
void close_event_logger() {
    fclose(event_file);
}

int main() {
    init_event_logger();

    for (int i = 0; i < 11; i++) {
        log_event("Event message ");
    }

    close_event_logger();

    return 0;
}