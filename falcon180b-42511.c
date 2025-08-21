//Falcon-180B DATASET v1.0 Category: System event logger ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENT_SIZE 512
#define MAX_EVENTS 100

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* event) {
    Event* new_event = malloc(sizeof(Event));
    if (new_event == NULL) {
        fprintf(stderr, "Error: Failed to allocate memory for new event.\n");
        exit(1);
    }

    strncpy(new_event->event, event, MAX_EVENT_SIZE - 1);
    new_event->event[MAX_EVENT_SIZE - 1] = '\0';

    time_t now = time(NULL);
    new_event->timestamp = now;

    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        fprintf(stderr, "Error: Failed to open event log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s - %ld\n", new_event->event, new_event->timestamp);

    fclose(log_file);
}

void print_events(Event* events, int num_events) {
    for (int i = 0; i < num_events; ++i) {
        printf("%s - %ld\n", events[i].event, events[i].timestamp);
    }
}

int main() {
    Event events[MAX_EVENTS];
    int num_events = 0;

    while (1) {
        char input[MAX_EVENT_SIZE];
        printf("Enter an event (or type 'q' to quit): ");
        fgets(input, MAX_EVENT_SIZE, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        log_event(input);
        events[num_events++] = (Event){.event = input,.timestamp = time(NULL) };

        if (num_events >= MAX_EVENTS) {
            printf("Event log is full. Please clear the log file.\n");
            break;
        }
    }

    print_events(events, num_events);

    return 0;
}