//Falcon-180B DATASET v1.0 Category: System event logger ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "events.log"

typedef struct event_s {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} event_t;

event_t events[MAX_EVENTS];
int event_count = 0;

void log_event(char* message) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer full\n");
        return;
    }

    strncpy(events[event_count].message, message, MAX_EVENT_SIZE);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void save_events() {
    FILE* file = fopen(EVENT_FILE, "w");

    if (file == NULL) {
        fprintf(stderr, "Failed to open event file\n");
        return;
    }

    for (int i = 0; i < event_count; i++) {
        fprintf(file, "%s - %ld\n", events[i].message, events[i].timestamp);
    }

    fclose(file);
}

void load_events() {
    FILE* file = fopen(EVENT_FILE, "r");

    if (file == NULL) {
        fprintf(stderr, "Failed to open event file\n");
        return;
    }

    char line[MAX_EVENT_SIZE];

    while (fgets(line, MAX_EVENT_SIZE, file)!= NULL) {
        log_event(line);
    }

    fclose(file);
}

int main() {
    load_events();

    char input[MAX_EVENT_SIZE];

    while (1) {
        printf("Enter an event: ");
        fgets(input, MAX_EVENT_SIZE, stdin);

        log_event(input);

        if (event_count >= MAX_EVENTS) {
            save_events();
        }
    }

    return 0;
}