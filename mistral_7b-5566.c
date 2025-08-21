//MISTRAL-7B DATASET v1.0 Category: System event logger ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 100

typedef struct {
    char event_type[EVENT_SIZE];
    char description[EVENT_SIZE];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int event_count = 0;

void log_event(const char *event_type, const char *description) {
    if (event_count >= MAX_EVENTS) {
        printf("Event log is full. Dropping event: %s - %s\n", event_type, description);
        return;
    }

    strncpy(events[event_count].event_type, event_type, EVENT_SIZE);
    strncpy(events[event_count].description, description, EVENT_SIZE);
    events[event_count++].timestamp = time(NULL);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 20; i++) {
        char event_type[EVENT_SIZE];
        char description[EVENT_SIZE];

        switch (rand() % 3) {
            case 0:
                strcpy(event_type, "INFO");
                sprintf(description, "Event %d: System is running smoothly.", i);
                break;
            case 1:
                strcpy(event_type, "WARNING");
                sprintf(description, "Event %d: Disk usage is above 80%.", i);
                break;
            case 2:
                strcpy(event_type, "ERROR");
                sprintf(description, "Event %d: Unexpected error occurred: %d.", i, rand() % 100);
                break;
        }

        log_event(event_type, description);
    }

    printf("\nTotal events logged: %d\n", event_count);

    for (int i = 0; i < event_count; i++) {
        printf("Event %d - %s: %s (%ld)\n", i, events[i].event_type, events[i].description, events[i].timestamp);
    }

    return 0;
}