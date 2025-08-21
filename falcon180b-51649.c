//Falcon-180B DATASET v1.0 Category: System event logger ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

static int event_count = 0;
static Event events[MAX_EVENTS];

void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer is full. Discarding event.\n");
        return;
    }

    strncpy(events[event_count].message, message, MAX_EVENT_SIZE);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void print_events() {
    if (event_count == 0) {
        printf("No events to display.\n");
        return;
    }

    printf("Event log:\n");
    printf("-----------------------------\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }
    printf("-----------------------------\n");
}

int main() {
    printf("Starting event logger...\n");

    log_event("Logger started.");
    log_event("Initializing system...");
    log_event("System initialized.");

    int choice;
    while (1) {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char message[MAX_EVENT_SIZE];
                printf("Enter event message: ");
                scanf("%s", message);
                log_event(message);
                break;
            case 2:
                print_events();
                break;
            case 3:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}