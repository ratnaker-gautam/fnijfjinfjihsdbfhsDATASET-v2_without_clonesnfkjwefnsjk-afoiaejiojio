//Falcon-180B DATASET v1.0 Category: System event logger ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_LENGTH 1024
#define MAX_EVENTS 1000

typedef struct {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

Event events[MAX_EVENTS];
int num_events = 0;

void log_event(const char* message) {
    if (num_events >= MAX_EVENTS) {
        printf("Event buffer full. Discarding event.\n");
        return;
    }

    time_t now = time(NULL);
    strncpy(events[num_events].message, message, MAX_EVENT_LENGTH);
    events[num_events].timestamp = now;
    num_events++;
}

void print_events() {
    if (num_events == 0) {
        printf("No events to display.\n");
        return;
    }

    printf("Event log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s (%ld)\n", events[i].message, events[i].timestamp);
    }
}

int main() {
    srand(time(NULL));

    log_event("System initialized.");

    int choice;
    while (1) {
        printf("Choose an action:\n");
        printf("1. Log an event\n");
        printf("2. Print event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                char message[MAX_EVENT_LENGTH];
                printf("Enter event message: ");
                scanf("%s", message);
                log_event(message);
                break;
            }
            case 2: {
                print_events();
                break;
            }
            case 3: {
                exit(0);
            }
            default: {
                printf("Invalid choice.\n");
            }
        }
    }

    return 0;
}