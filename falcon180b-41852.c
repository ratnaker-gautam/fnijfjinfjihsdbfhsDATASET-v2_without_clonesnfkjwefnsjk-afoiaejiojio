//Falcon-180B DATASET v1.0 Category: System event logger ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENT_SIZE 1024
#define MAX_EVENTS 1000

typedef struct {
    char message[MAX_EVENT_SIZE];
    time_t timestamp;
} Event;

int num_events = 0;
Event events[MAX_EVENTS];

void log_event(const char* message) {
    if (num_events >= MAX_EVENTS) {
        printf("Error: event buffer is full.\n");
        return;
    }

    strncpy(events[num_events].message, message, MAX_EVENT_SIZE);
    events[num_events++].timestamp = time(NULL);
}

void print_events() {
    for (int i = 0; i < num_events; i++) {
        printf("Event %d: %s\n", i+1, events[i].message);
        printf("Timestamp: %s\n", ctime(&events[i].timestamp));
        printf("\n");
    }
}

int main() {
    log_event("Program started.");

    int choice;
    do {
        printf("Choose an option:\n");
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
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 3);

    return 0;
}