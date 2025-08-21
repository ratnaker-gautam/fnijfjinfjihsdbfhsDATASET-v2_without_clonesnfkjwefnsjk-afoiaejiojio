//Falcon-180B DATASET v1.0 Category: System event logger ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

void log_event(const char *event) {
    Event *event_log = (Event *)malloc(sizeof(Event));
    strncpy(event_log->event, event, MAX_EVENT_LENGTH);
    event_log->timestamp = time(NULL);
    printf("Event logged: %s\n", event_log->event);
}

void display_event_log() {
    FILE *log_file = fopen("event_log.txt", "r");
    if (log_file == NULL) {
        printf("Event log is empty.\n");
        return;
    }

    Event event_buffer;
    while (fread(&event_buffer, sizeof(Event), 1, log_file) == 1) {
        printf("Event: %s\nTimestamp: %s\n", event_buffer.event, ctime(&event_buffer.timestamp));
    }

    fclose(log_file);
}

int main() {
    log_event("Program started.");

    int choice;
    do {
        printf("Choose an option:\n1. Log an event\n2. Display event log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char event[MAX_EVENT_LENGTH];
                printf("Enter event to log:\n");
                scanf("%s", event);
                log_event(event);
                break;
            case 2:
                display_event_log();
                break;
            case 3:
                log_event("Program exited.");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}