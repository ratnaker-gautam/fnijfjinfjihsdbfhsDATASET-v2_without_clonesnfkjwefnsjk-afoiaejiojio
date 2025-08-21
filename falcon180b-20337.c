//Falcon-180B DATASET v1.0 Category: System event logger ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 1024

// Event structure
typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

// Event log structure
typedef struct {
    Event events[MAX_EVENTS];
    int num_events;
} EventLog;

// Function to initialize the event log
void init_event_log(EventLog *log) {
    memset(log, 0, sizeof(EventLog));
}

// Function to add an event to the log
void add_event(EventLog *log, const char *message) {
    if (log->num_events >= MAX_EVENTS) {
        printf("Event log is full. Cannot add more events.\n");
        return;
    }

    time_t now = time(NULL);
    strncpy(log->events[log->num_events].message, message, MAX_EVENT_LENGTH);
    log->events[log->num_events].timestamp = now;
    log->num_events++;
}

// Function to display the event log
void display_event_log(const EventLog *log) {
    if (log->num_events == 0) {
        printf("Event log is empty.\n");
        return;
    }

    printf("Event log:\n");
    printf("-----------------\n");
    for (int i = 0; i < log->num_events; i++) {
        printf("%s (%ld)\n", log->events[i].message, log->events[i].timestamp);
    }
}

// Main function
int main() {
    EventLog log;
    init_event_log(&log);

    add_event(&log, "Program started");

    int choice;
    do {
        printf("\nOptions:\n");
        printf("1. Add event\n");
        printf("2. Display event log\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[MAX_EVENT_LENGTH];
                printf("Enter event message: ");
                scanf("%s", message);
                add_event(&log, message);
                break;
            case 2:
                display_event_log(&log);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}