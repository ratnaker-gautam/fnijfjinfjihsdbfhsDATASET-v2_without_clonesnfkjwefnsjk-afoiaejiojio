//Falcon-180B DATASET v1.0 Category: System event logger ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

#define MAX_EVENTS 100
#define MAX_EVENT_SIZE 1024
#define EVENT_FILE "/var/log/events.log"

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(char* event) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Maximum number of events reached.\n");
        return;
    }

    strncpy(events[event_count].event, event, MAX_EVENT_SIZE - 1);
    events[event_count].event[MAX_EVENT_SIZE - 1] = '\0';
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void write_events_to_file() {
    FILE* file = fopen(EVENT_FILE, "w");
    if (file == NULL) {
        fprintf(stderr, "Unable to open event file.\n");
        return;
    }

    for (int i = 0; i < event_count; i++) {
        fprintf(file, "%s %ld\n", events[i].event, events[i].timestamp);
    }

    fclose(file);
}

int main() {
    log_event("Program started.");

    // Example events
    log_event("User logged in.");
    log_event("File uploaded.");
    log_event("Database query executed.");

    write_events_to_file();

    return 0;
}