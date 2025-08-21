//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define MAX_EVENT_LENGTH 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "events.log"

typedef struct event_t {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} event_t;

int event_count = 0;
event_t events[MAX_EVENTS];

void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer full.\n");
        return;
    }

    strncpy(events[event_count].message, message, MAX_EVENT_LENGTH);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void write_events_to_file() {
    FILE* file = fopen(EVENT_FILE, "w");
    if (file == NULL) {
        fprintf(stderr, "Failed to open event file for writing.\n");
        return;
    }

    for (int i = 0; i < event_count; i++) {
        fprintf(file, "%s - %ld\n", events[i].message, events[i].timestamp);
    }

    fclose(file);
}

int main() {
    log_event("Program started.");

    // Example events
    log_event("File opened successfully.");
    log_event("Network connection established.");

    write_events_to_file();

    return 0;
}