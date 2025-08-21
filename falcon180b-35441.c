//Falcon-180B DATASET v1.0 Category: System event logger ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000
#define MAX_EVENT_LENGTH 1024

struct event {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
};

int event_count = 0;
struct event events[MAX_EVENTS];

void log_event(const char* message) {
    if (event_count >= MAX_EVENTS) {
        fprintf(stderr, "Event buffer full, dropping event.\n");
        return;
    }

    strncpy(events[event_count].message, message, MAX_EVENT_LENGTH - 1);
    events[event_count].message[MAX_EVENT_LENGTH - 1] = '\0';

    time(&events[event_count].timestamp);

    event_count++;
}

void print_events() {
    if (event_count == 0) {
        printf("No events to display.\n");
        return;
    }

    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s (%ld)\n", events[i].message, events[i].timestamp);
    }
}

int main() {
    log_event("Program started.");

    int choice;
    while (1) {
        printf("Enter choice:\n1. Log event\n2. Print event log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter event message:\n");
                char message[MAX_EVENT_LENGTH];
                fgets(message, MAX_EVENT_LENGTH, stdin);
                log_event(message);
                break;
            case 2:
                print_events();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}