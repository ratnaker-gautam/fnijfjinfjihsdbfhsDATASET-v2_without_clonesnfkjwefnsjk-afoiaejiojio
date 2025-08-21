//Falcon-180B DATASET v1.0 Category: System event logger ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

struct event {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
};

int main() {
    struct event events[MAX_EVENTS];
    int num_events = 0;

    // Initialize the event logger
    printf("Event Logger Initialized\n");

    // Log an event
    void log_event(char* message) {
        if (num_events >= MAX_EVENTS) {
            printf("Event buffer full\n");
            return;
        }

        strncpy(events[num_events].message, message, MAX_EVENT_LENGTH);
        events[num_events].timestamp = time(NULL);
        num_events++;

        printf("Event logged: %s\n", message);
    }

    // Query the event log
    void query_events() {
        if (num_events == 0) {
            printf("No events found\n");
            return;
        }

        printf("Event Log:\n");
        for (int i = 0; i < num_events; i++) {
            printf("%s (%ld)\n", events[i].message, events[i].timestamp);
        }
    }

    // Main loop
    while (1) {
        printf("> ");
        char input[MAX_EVENT_LENGTH];
        fgets(input, MAX_EVENT_LENGTH, stdin);

        if (strcmp(input, "log") == 0) {
            char message[MAX_EVENT_LENGTH];
            printf("Enter event message: ");
            fgets(message, MAX_EVENT_LENGTH, stdin);
            log_event(message);
        } else if (strcmp(input, "query") == 0) {
            query_events();
        } else if (strcmp(input, "exit") == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}