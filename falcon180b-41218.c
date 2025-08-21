//Falcon-180B DATASET v1.0 Category: System event logger ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EVENTS 100
#define EVENT_SIZE 64

typedef struct event {
    char message[EVENT_SIZE];
    time_t timestamp;
} Event;

void log_event(Event* events, int num_events, const char* message) {
    time_t now = time(NULL);
    strncpy(events[num_events].message, message, EVENT_SIZE - 1);
    events[num_events].timestamp = now;
    num_events++;
}

void print_events(Event* events, int num_events) {
    for (int i = 0; i < num_events; i++) {
        printf("%s - %s\n", ctime(&events[i].timestamp), events[i].message);
    }
}

int main() {
    Event events[MAX_EVENTS];
    int num_events = 0;

    log_event(events, num_events, "Program started");

    int choice;
    do {
        printf("\nChoose an option:\n");
        printf("1. Log an event\n");
        printf("2. Print event log\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char message[EVENT_SIZE];
            printf("Enter event message: ");
            scanf("%s", message);
            log_event(events, num_events, message);
            break;
        case 2:
            print_events(events, num_events);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    } while (choice!= 3);

    return 0;
}