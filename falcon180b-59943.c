//Falcon-180B DATASET v1.0 Category: System event logger ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "event.log"

typedef struct event {
    time_t timestamp;
    char message[MAX_EVENT_SIZE];
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(char* message) {
    Event new_event;
    strncpy(new_event.message, message, MAX_EVENT_SIZE);
    new_event.timestamp = time(NULL);
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer full! Discarding event: %s\n", message);
        return;
    }
    events[event_count++] = new_event;
}

void write_events_to_file() {
    FILE* event_file = fopen(EVENT_FILE, "w");
    if (!event_file) {
        fprintf(stderr, "Failed to open event file for writing!\n");
        return;
    }
    for (int i = 0; i < event_count; i++) {
        fprintf(event_file, "%ld: %s\n", events[i].timestamp, events[i].message);
    }
    fclose(event_file);
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Write events to file and clear buffer\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event_message[MAX_EVENT_SIZE];
                printf("Enter event message: ");
                scanf("%s", event_message);
                log_event(event_message);
                break;
            case 2:
                write_events_to_file();
                event_count = 0;
                printf("Events written to file and buffer cleared.\n");
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 3);

    return 0;
}