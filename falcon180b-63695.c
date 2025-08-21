//Falcon-180B DATASET v1.0 Category: System event logger ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <errno.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "events.log"

typedef struct event {
    time_t timestamp;
    char message[MAX_EVENT_SIZE];
} Event;

void log_event(Event *event) {
    FILE *file;
    int count = 0;

    file = fopen(EVENT_FILE, "a");
    if (file == NULL) {
        fprintf(stderr, "Error opening event file: %s\n", strerror(errno));
        return;
    }

    fprintf(file, "%ld: %s\n", event->timestamp, event->message);
    fclose(file);
}

int main() {
    Event events[MAX_EVENTS];
    int event_count = 0;
    char input[MAX_EVENT_SIZE];

    while (1) {
        printf("Enter an event (or 'q' to quit): ");
        fgets(input, MAX_EVENT_SIZE, stdin);

        if (strcmp(input, "q") == 0) {
            break;
        }

        if (event_count >= MAX_EVENTS) {
            printf("Event buffer is full.\n");
            continue;
        }

        Event *event = &events[event_count];
        event->timestamp = time(NULL);
        strncpy(event->message, input, MAX_EVENT_SIZE - 1);
        event->message[MAX_EVENT_SIZE - 1] = '\0';

        log_event(event);
        event_count++;
    }

    return 0;
}