//Falcon-180B DATASET v1.0 Category: System event logger ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LENGTH 100
#define MAX_EVENTS 1000
#define EVENT_FILE "events.log"

struct event {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
};

int event_count = 0;

void log_event(char* message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full, cannot log event.\n");
        return;
    }

    struct event event;
    strncpy(event.message, message, MAX_EVENT_LENGTH);
    event.timestamp = time(NULL);

    FILE* event_file = fopen(EVENT_FILE, "a");
    if (event_file == NULL) {
        printf("Cannot open event file for logging.\n");
        return;
    }

    fprintf(event_file, "%s\t%ld\n", event.message, event.timestamp);
    fclose(event_file);

    event_count++;
}

void print_events() {
    FILE* event_file = fopen(EVENT_FILE, "r");
    if (event_file == NULL) {
        printf("Cannot open event file for printing.\n");
        return;
    }

    char line[MAX_EVENT_LENGTH];
    while (fgets(line, MAX_EVENT_LENGTH, event_file)!= NULL) {
        printf("%s", line);
    }

    fclose(event_file);
}

int main() {
    log_event("Program started.");

    // Do something interesting here

    log_event("Program finished.");

    return 0;
}