//Falcon-180B DATASET v1.0 Category: System event logger ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 256

typedef struct {
    char event[MAX_EVENT_LENGTH];
    time_t timestamp;
} Event;

int num_events = 0;
Event events[MAX_EVENTS];

void log_event(const char* event) {
    if (num_events >= MAX_EVENTS) {
        printf("Event log is full.\n");
        return;
    }

    strncpy(events[num_events].event, event, MAX_EVENT_LENGTH);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", events[i].event, ctime(&events[i].timestamp));
    }
}

int main() {
    log_event("Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter event: ");
                scanf("%s", events[num_events-1].event);
                break;
            case 2:
                print_events();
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