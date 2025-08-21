//Falcon-180B DATASET v1.0 Category: System event logger ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 256

typedef struct {
    char type[MAX_EVENT_LENGTH];
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

int event_count = 0;
Event events[MAX_EVENTS];

void log_event(char* type, char* message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full, cannot log event.\n");
        return;
    }

    strncpy(events[event_count].type, type, MAX_EVENT_LENGTH);
    strncpy(events[event_count].message, message, MAX_EVENT_LENGTH);
    events[event_count].timestamp = time(NULL);

    event_count++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s (%ld)\n", events[i].type, events[i].message, events[i].timestamp);
    }
}

int main() {
    log_event("INFO", "Program started.");

    int choice;
    while (1) {
        printf("\nEnter choice:\n1. Log INFO event\n2. Log WARNING event\n3. Log ERROR event\n4. Print event log\n5. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                log_event("INFO", "INFO event logged.");
                break;
            case 2:
                log_event("WARNING", "WARNING event logged.");
                break;
            case 3:
                log_event("ERROR", "ERROR event logged.");
                break;
            case 4:
                print_events();
                break;
            case 5:
                printf("Exiting program...\n");
                return 0;
            default:
                printf("Invalid choice, try again.\n");
        }
    }

    return 0;
}