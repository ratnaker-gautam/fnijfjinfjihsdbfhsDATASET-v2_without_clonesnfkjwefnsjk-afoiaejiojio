//Falcon-180B DATASET v1.0 Category: System event logger ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_SIZE 1024

typedef struct {
    time_t timestamp;
    char message[MAX_EVENT_SIZE];
} Event;

void add_event(Event* events, int num_events, const char* message) {
    if (num_events >= MAX_EVENTS) {
        printf("Event logger is full. Cannot add more events.\n");
        return;
    }

    strncpy(events[num_events].message, message, MAX_EVENT_SIZE);
    events[num_events].timestamp = time(NULL);
    num_events++;
}

void display_events(Event* events, int num_events) {
    printf("Event Log:\n");
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

int main() {
    Event events[MAX_EVENTS];
    int num_events = 0;

    add_event(events, num_events, "Program started.");

    int choice;
    while (1) {
        printf("\nEvent Logger Menu:\n");
        printf("1. Add Event\n");
        printf("2. Display Events\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter event message: ");
                char message[MAX_EVENT_SIZE];
                scanf("%s", message);
                add_event(events, num_events, message);
                break;
            case 2:
                display_events(events, num_events);
                break;
            case 3:
                printf("Exiting...\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}