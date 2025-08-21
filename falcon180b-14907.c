//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

typedef struct {
    char type[MAX_EVENT_LENGTH];
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

void log_event(Event* event) {
    FILE* log_file = fopen("event_log.txt", "a");
    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s: %s (%ld)\n", event->type, event->message, event->timestamp);
    fclose(log_file);
}

int main() {
    Event events[MAX_EVENTS];
    int event_count = 0;

    while (1) {
        // Prompt user for event type and message
        printf("Enter event type (max %d characters): ", MAX_EVENT_LENGTH - 1);
        scanf("%99s", events[event_count].type);

        printf("Enter event message (max %d characters): ", MAX_EVENT_LENGTH - 1);
        scanf("%99s", events[event_count].message);

        // Get current timestamp
        time_t now = time(NULL);
        events[event_count].timestamp = now;

        // Log event
        log_event(&events[event_count]);

        // Increment event count
        event_count++;

        // Check if we need to wrap around
        if (event_count == MAX_EVENTS) {
            event_count = 0;
        }
    }

    return 0;
}