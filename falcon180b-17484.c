//Falcon-180B DATASET v1.0 Category: System event logger ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

// Struct to hold event information
typedef struct {
    char type[MAX_EVENT_LENGTH];
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

// Function to log an event
void log_event(Event* event) {
    FILE* log_file = fopen("event_log.txt", "a");

    if (log_file == NULL) {
        printf("Error: Could not open log file.\n");
        exit(1);
    }

    fprintf(log_file, "%s: %s (%ld)\n", event->type, event->message, event->timestamp);

    fclose(log_file);
}

// Function to generate a random event
Event generate_event() {
    Event event;

    strcpy(event.type, "Random");
    sprintf(event.message, "Event %d occurred at %ld", rand() % 100, time(NULL));
    event.timestamp = time(NULL);

    return event;
}

// Main function
int main() {
    srand(time(NULL));

    Event events[MAX_EVENTS];
    int num_events = 0;

    while (num_events < MAX_EVENTS) {
        Event new_event = generate_event();
        log_event(&new_event);
        events[num_events++] = new_event;
    }

    return 0;
}