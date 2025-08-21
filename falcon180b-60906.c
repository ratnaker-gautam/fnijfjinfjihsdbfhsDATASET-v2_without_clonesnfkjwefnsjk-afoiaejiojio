//Falcon-180B DATASET v1.0 Category: System event logger ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 256

typedef struct {
    time_t timestamp;
    char event[MAX_EVENT_LENGTH];
} Event;

FILE *logfile;
Event events[MAX_EVENTS];
int num_events = 0;

void init_logger() {
    logfile = fopen("event_log.txt", "w");
    if (logfile == NULL) {
        fprintf(stderr, "Error: Could not open logfile.\n");
        exit(EXIT_FAILURE);
    }
}

void log_event(const char *event) {
    if (num_events >= MAX_EVENTS) {
        fprintf(stderr, "Error: Maximum number of events exceeded.\n");
        return;
    }

    strncpy(events[num_events].event, event, MAX_EVENT_LENGTH);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void write_log() {
    if (num_events == 0) {
        fprintf(logfile, "No events to log.\n");
        return;
    }

    fprintf(logfile, "Timestamp\tEvent\n");
    for (int i = 0; i < num_events; i++) {
        fprintf(logfile, "%ld\t%s\n", events[i].timestamp, events[i].event);
    }
}

void close_logger() {
    write_log();
    fclose(logfile);
}

int main() {
    init_logger();

    log_event("Program started");

    // Example event logging
    log_event("User logged in");
    log_event("File opened");
    log_event("Data written to file");
    log_event("File closed");

    close_logger();

    return 0;
}