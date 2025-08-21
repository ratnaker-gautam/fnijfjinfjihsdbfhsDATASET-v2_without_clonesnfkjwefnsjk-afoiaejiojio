//Falcon-180B DATASET v1.0 Category: System event logger ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "events.log"

typedef struct event_s {
    time_t timestamp;
    char message[MAX_EVENT_SIZE];
} event_t;

event_t events[MAX_EVENTS];
int event_count = 0;

void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer full. Discarding event.\n");
        return;
    }

    event_t* event = &events[event_count++];
    event->timestamp = time(NULL);
    strncpy(event->message, message, MAX_EVENT_SIZE - 1);
    event->message[MAX_EVENT_SIZE - 1] = '\0';

    FILE* event_file = fopen(EVENT_FILE, "a");
    if (!event_file) {
        fprintf(stderr, "Failed to open event file for writing.\n");
        return;
    }

    fprintf(event_file, "%ld: %s\n", event->timestamp, event->message);
    fclose(event_file);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < 100; ++i) {
        const char* messages[] = {
            "Starting program...",
            "Initializing...",
            "Loading data...",
            "Processing...",
            "Finished."
        };

        int message_index = rand() % 5;
        log_event(messages[message_index]);

        sleep(1);
    }

    return 0;
}