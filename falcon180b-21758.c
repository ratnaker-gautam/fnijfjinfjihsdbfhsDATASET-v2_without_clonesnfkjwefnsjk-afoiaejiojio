//Falcon-180B DATASET v1.0 Category: System event logger ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 50

typedef struct {
    char event[EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(char* event) {
    Event* new_event = malloc(sizeof(Event));
    if (new_event == NULL) {
        printf("Error: Memory allocation failed\n");
        return;
    }

    strncpy(new_event->event, event, EVENT_SIZE - 1);
    new_event->event[EVENT_SIZE - 1] = '\0';

    time_t now = time(NULL);
    new_event->timestamp = now;

    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: Failed to open log file\n");
        free(new_event);
        return;
    }

    fprintf(log_file, "%s - %ld\n", new_event->event, new_event->timestamp);
    fclose(log_file);

    free(new_event);
}

int main() {
    srand(time(NULL));

    int num_events = rand() % MAX_EVENTS + 1;

    for (int i = 0; i < num_events; i++) {
        char event[EVENT_SIZE];
        sprintf(event, "Event %d", i + 1);
        log_event(event);
    }

    return 0;
}