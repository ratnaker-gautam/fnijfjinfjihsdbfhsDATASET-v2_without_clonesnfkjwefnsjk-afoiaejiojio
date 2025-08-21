//Falcon-180B DATASET v1.0 Category: System event logger ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 10000

typedef struct {
    char event[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(const char* event) {
    Event* new_event = malloc(sizeof(Event));
    if (new_event == NULL) {
        fprintf(stderr, "Failed to allocate memory for event\n");
        return;
    }

    strncpy(new_event->event, event, MAX_EVENT_SIZE - 1);
    new_event->event[MAX_EVENT_SIZE - 1] = '\0';

    time_t now = time(NULL);
    new_event->timestamp = now;

    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        fprintf(stderr, "Failed to open log file\n");
        free(new_event);
        return;
    }

    fprintf(log_file, "%s - %ld\n", new_event->event, new_event->timestamp);
    fclose(log_file);
}

int main() {
    srand(time(NULL));

    int num_events = rand() % MAX_EVENTS + 1;

    for (int i = 0; i < num_events; i++) {
        char event[MAX_EVENT_SIZE];
        sprintf(event, "Event %d", i + 1);
        log_event(event);
    }

    return 0;
}