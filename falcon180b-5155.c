//Falcon-180B DATASET v1.0 Category: System event logger ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 80

struct event {
    char type[EVENT_SIZE];
    char message[EVENT_SIZE];
    time_t timestamp;
};

int event_count = 0;
struct event events[MAX_EVENTS];

void log_event(char *type, char *message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event logger is full.\n");
        return;
    }

    strncpy(events[event_count].type, type, EVENT_SIZE);
    strncpy(events[event_count].message, message, EVENT_SIZE);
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
    log_event("Startup", "Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char type[EVENT_SIZE];
                char message[EVENT_SIZE];
                printf("Enter event type: ");
                scanf("%s", type);
                printf("Enter event message: ");
                scanf("%s", message);
                log_event(type, message);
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