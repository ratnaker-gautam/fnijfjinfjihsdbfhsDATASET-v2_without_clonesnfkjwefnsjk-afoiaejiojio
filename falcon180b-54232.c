//Falcon-180B DATASET v1.0 Category: System event logger ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define EVENT_BUFFER_SIZE 1024

typedef struct event {
    char description[EVENT_BUFFER_SIZE];
    time_t timestamp;
} Event;

FILE *event_file;
Event events[MAX_EVENTS];
int event_count = 0;

void init_event_logger() {
    event_file = fopen("events.log", "w");
    if (event_file == NULL) {
        printf("Error: Could not open event log file.\n");
        exit(1);
    }
}

void log_event(const char *description) {
    if (event_count >= MAX_EVENTS) {
        printf("Error: Event buffer is full.\n");
        return;
    }

    strncpy(events[event_count].description, description, EVENT_BUFFER_SIZE - 1);
    events[event_count].description[EVENT_BUFFER_SIZE - 1] = '\0';

    time_t now = time(NULL);
    events[event_count].timestamp = now;

    fprintf(event_file, "%.24s - %s\n", ctime(&now), events[event_count].description);

    event_count++;
}

void close_event_logger() {
    fclose(event_file);
}

int main() {
    init_event_logger();

    log_event("Program started");

    // Your program logic here

    log_event("Program finished");

    close_event_logger();

    return 0;
}