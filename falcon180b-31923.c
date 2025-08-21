//Falcon-180B DATASET v1.0 Category: System event logger ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define MAX_EVENT_LENGTH 100

struct event {
    char message[MAX_EVENT_LENGTH];
    time_t timestamp;
};

int event_count = 0;
struct event events[MAX_EVENTS];

void log_event(char* message) {
    if (event_count >= MAX_EVENTS) {
        printf("Event buffer full.\n");
        return;
    }

    strncpy(events[event_count].message, message, MAX_EVENT_LENGTH);
    events[event_count].timestamp = time(NULL);
    event_count++;
}

void print_events() {
    printf("Event log:\n");
    for (int i = 0; i < event_count; i++) {
        printf("%s - %ld\n", events[i].message, events[i].timestamp);
    }
}

int main() {
    log_event("Program started.");

    int choice;
    do {
        printf("\nChoose an option:\n1. Log event\n2. Print event log\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter event message: ");
                char message[MAX_EVENT_LENGTH];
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