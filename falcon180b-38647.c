//Falcon-180B DATASET v1.0 Category: System event logger ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000
#define EVENT_FILE "event_log.txt"

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        return;
    }

    strncpy(events[event_count].message, message, MAX_EVENT_SIZE);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void save_events() {
    FILE* event_file = fopen(EVENT_FILE, "w");

    if (event_file == NULL) {
        printf("Error: Could not open event log file.\n");
        return;
    }

    for (int i = 0; i < event_count; i++) {
        fprintf(event_file, "%s (%ld)\n", events[i].message, events[i].timestamp);
    }

    fclose(event_file);
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("\nEvent Logger Menu:\n");
        printf("1. Log an event\n");
        printf("2. Save events to file\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char message[MAX_EVENT_SIZE];
            printf("Enter your message: ");
            scanf("%s", message);
            log_event(message);
            break;
        case 2:
            save_events();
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